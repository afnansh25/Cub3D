#!/bin/bash

# Valgrind Test Runner for Cub3D
# Runs valgrind on all test files and saves reports in organized directories

VALGRIND_CMD="valgrind --leak-check=full --leak-resolution=high -s --track-origins=yes --track-fds=yes --show-leak-kinds=all"
REPORT_DIR="valgrind_reports"
SUMMARY_FILE="$REPORT_DIR/summary.txt"

# Colors for output
GREEN='\033[0;32m'
RED='\033[0;31m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

# Counters
total=0
passed=0
failed=0

echo "=========================================="
echo "  Valgrind Memory Leak Testing - Cub3D"
echo "=========================================="
echo ""

# Create summary file
echo "Valgrind Memory Leak Test Summary" > "$SUMMARY_FILE"
echo "Date: $(date)" >> "$SUMMARY_FILE"
echo "========================================" >> "$SUMMARY_FILE"
echo "" >> "$SUMMARY_FILE"

# Function to run valgrind test
run_test() {
    local file=$1
    local category=$2
    local subcategory=$3
    local filename=$(basename "$file" .cub)
    
    # Create report directory structure
    if [ -n "$subcategory" ]; then
        mkdir -p "$REPORT_DIR/$category/$subcategory"
        local report_file="$REPORT_DIR/$category/$subcategory/${filename}.log"
        local display_path="$category/$subcategory/$filename"
    else
        mkdir -p "$REPORT_DIR/$category"
        local report_file="$REPORT_DIR/$category/${filename}.log"
        local display_path="$category/$filename"
    fi
    
    total=$((total + 1))
    
    echo -n "Testing: $display_path ... "
    
    # Run valgrind and save output
    timeout 3 $VALGRIND_CMD ./cub3D "$file" > /dev/null 2> "$report_file"
    
    # Check for leaks and errors
    has_leaks=0
    has_errors=0
    
    # Check for memory leaks
    if ! grep -q "All heap blocks were freed -- no leaks are possible" "$report_file"; then
        has_leaks=1
    fi
    
    # Check for valgrind errors (excluding inherited FD warnings)
    if grep -q "ERROR SUMMARY:" "$report_file"; then
        error_count=$(grep "ERROR SUMMARY:" "$report_file" | grep -oP '\d+(?= errors)' | head -1)
        if [ -n "$error_count" ] && [ "$error_count" != "0" ]; then
            has_errors=1
        fi
    fi
    
    if [ $has_leaks -eq 0 ] && [ $has_errors -eq 0 ]; then
        echo -e "${GREEN}PASS${NC}"
        echo "[$display_path] PASS - No leaks, No errors" >> "$SUMMARY_FILE"
        passed=$((passed + 1))
    else
        echo -e "${RED}FAIL${NC}"
        
        if [ $has_leaks -eq 1 ]; then
            echo "[$display_path] FAIL - Memory leaks detected!" >> "$SUMMARY_FILE"
            grep -A 5 "HEAP SUMMARY" "$report_file" >> "$SUMMARY_FILE"
        fi
        
        if [ $has_errors -eq 1 ]; then
            echo "[$display_path] FAIL - Valgrind errors: $error_count" >> "$SUMMARY_FILE"
            grep "ERROR SUMMARY" "$report_file" >> "$SUMMARY_FILE"
        fi
        
        echo "" >> "$SUMMARY_FILE"
        failed=$((failed + 1))
    fi
}

echo "Testing map_test BAD maps (should fail gracefully without leaks)..."
echo "-----------------------------------------------------------"
for file in map_test/bad/*.cub; do
    run_test "$file" "map_test" "bad"
done

echo ""
echo "Testing map_test GOOD maps (should work without leaks)..."
echo "-----------------------------------------------------------"
for file in map_test/good/*.cub; do
    run_test "$file" "map_test" "good"
done

echo ""
echo "Testing ourmaps BAD maps (should fail gracefully without leaks)..."
echo "-----------------------------------------------------------"
for file in ourmaps/bad/*.cub; do
    run_test "$file" "ourmaps" "bad"
done

# Check if there are good maps in ourmaps root
if ls ourmaps/*.cub 1> /dev/null 2>&1; then
    echo ""
    echo "Testing ourmaps root level maps..."
    echo "-----------------------------------------------------------"
    for file in ourmaps/*.cub; do
        [ -f "$file" ] || continue
        run_test "$file" "ourmaps" ""
    done
fi

echo ""
echo "=========================================="
echo "  Test Results Summary"
echo "=========================================="
echo -e "Total tests:  $total"
echo -e "${GREEN}Passed:       $passed${NC}"
echo -e "${RED}Failed:       $failed${NC}"
echo ""
echo "Reports saved in: $REPORT_DIR/"
echo "  ├─ map_test/good/*.log"
echo "  ├─ map_test/bad/*.log"
echo "  └─ ourmaps/bad/*.log"
echo ""
echo "Summary saved in: $SUMMARY_FILE"
echo "=========================================="

# Append summary to file
echo "" >> "$SUMMARY_FILE"
echo "========================================" >> "$SUMMARY_FILE"
echo "Total tests:  $total" >> "$SUMMARY_FILE"
echo "Passed:       $passed" >> "$SUMMARY_FILE"
echo "Failed:       $failed" >> "$SUMMARY_FILE"
echo "========================================" >> "$SUMMARY_FILE"

# Exit with appropriate code
if [ $failed -gt 0 ]; then
    exit 1
else
    exit 0
fi

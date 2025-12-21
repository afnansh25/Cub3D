/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_map.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maabdulr <maabdulr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/16 16:03:48 by maabdulr          #+#    #+#             */
/*   Updated: 2025/12/16 16:54:35 by maabdulr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int check_allowed_chars(char **map)
{
    int i;
    int j;
    char c;

    i = 0;
    while (map[i])
    {
        j = 0;
        while (map[i][j])
        {
            c = map[i][j];
            if (c == '\n')
            {
                j++;
                continue;
            }
            if (c != '0' && c != '1' && c != ' ' && c != 'N' && c != 'S'
                && c != 'E' && c != 'W')
                return (error_msg("Invalid character in map"));
            j++;
        }
        i++;
    }
    return (0);
}

int check_player(char **map)
{
    int i;
    int j;
    int player_count;
    char c;

    player_count = 0;
    i = 0;
    while (map[i])
    {
        j = 0;
        while (map[i][j])
        {
            c = map[i][j];
            if (c == '\n')
            {
                j++;
                continue;
            }
            if (c == 'N' || c == 'S' || c == 'E' || c == 'W')
                player_count++;
            j++;
        }
        i++;
    }
    if (player_count != 1)
        return (error_msg("Invalid number of player start positions"));
    return (0);
}

int is_invalid_neighbor(char **map, int row, int col)
{
    if (row < 0)
        return (1);
    if (!map[row])
        return (1);
    if (col < 0)
        return (1);
    if (col >= line_len(map[row]))
        return (1);
    if (map[row][col] == ' ')
        return (1);
    return (0);
}

int check_map_closed(char **map)
{
    int i;
    int j;
    char c;

    i = 0;
    while (map[i])
    {
        j = 0;
        while (map[i][j])
        {
            c = map[i][j];
            if (c == '\n')
            {
                j++;
                continue;
            }
            if (c == '0' || c == 'N' || c == 'S' || c == 'E' || c == 'W')
            {
                if (is_invalid_neighbor(map, i - 1, j) ||
                    is_invalid_neighbor(map, i + 1, j) ||
                    is_invalid_neighbor(map, i, j - 1) ||
                    is_invalid_neighbor(map, i, j + 1))
                    return (error_msg("Map is not closed"));
            }
            j++;
        }
        i++;
    }
    return (0);
}

int validate_map(char **map)
{
    int i;
    int j;
    int found_empty;
    int has_content;

    if (check_allowed_chars(map))
        return (1);
    if (check_player(map))
        return (1);
    if (check_map_closed(map))
        return (1);
    
    // Check for map content after empty lines
    i = 0;
    found_empty = 0;
    while (map[i])
    {
        j = 0;
        has_content = 0;
        while (map[i][j])
        {
            if (map[i][j] != ' ' && map[i][j] != '\t' && map[i][j] != '\n')
            {
                has_content = 1;
                break;
            }
            j++;
        }
        if (!has_content)
            found_empty = 1;
        else if (found_empty)
            return (error_msg("Invalid map: content after empty line"));
        i++;
    }
    return (0);
}
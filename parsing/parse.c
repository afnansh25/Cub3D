/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maram <maram@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 13:02:46 by maabdulr          #+#    #+#             */
/*   Updated: 2025/12/26 16:42:48 by maram            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	check_args(int ac, char **av)
{
	int	len;

	if (ac != 2)
	{
		printf("Error\nWrite *.cub file only\n");
		return (1);
	}
	len = ft_strlen(av[1]);
	if (len < 5)
	{
		printf("Error\nFilename too short (minimum: x.cub)\n");
		return (1);
	}
	if (ft_strncmp(av[1] + (len - 4), ".cub", 4) != 0)
	{
		printf("Error\nWrite *.cub file only\n");
		return (1);
	}
	return (0);
}

static int	read_file_size(int fd, int *total_bytes)
{
	int		bytes_read;
	char	buffer[4096];

	*total_bytes = 0;
	bytes_read = read(fd, buffer, sizeof(buffer));
	while (bytes_read > 0)
	{
		*total_bytes += bytes_read;
		if (*total_bytes > MAX_BYTES)
			return (error_msg("File too large (max 100KB)"));
		bytes_read = read(fd, buffer, sizeof(buffer));
	}
	if (bytes_read < 0)
		return (error_msg("Error reading file"));
	return (0);
}

int	check_file(char *file)
{
	int		fd;
	int		total_bytes;

	fd = open(file, O_RDONLY | O_NOFOLLOW);
	if (fd == -1)
		return (error_msg("Cannot open file"));
	if (read_file_size(fd, &total_bytes))
		return (close(fd), 1);
	close(fd);
	if (total_bytes == 0)
		return (error_msg("Empty file"));
	return (0);
}

int	parse(char *av, t_parse *parser)
{
	int	fd;

	if (check_file(av))
		return (1);
	fd = open(av, O_RDONLY);
	if (fd < 0)
		return (error_msg("File not found"));
	if (parse_elements(fd, parser) == 1)
	{
		close(fd);
		return (1);
	}
	close(fd);
	if (parse_map(av, parser) == 1)
	{
		return (1);
	}
	return (0);
}

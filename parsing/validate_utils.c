/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maram <maram@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/24 16:17:04 by maram             #+#    #+#             */
/*   Updated: 2025/12/24 16:55:28 by maram            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	is_walkable(char c)
{
	return (c == '0' || c == 'N' || c == 'S' || c == 'E' || c == 'W');
}

static int	check_map_closed(char **map)
{
	int	i;
	int	j;

	i = 0;
	while (map[i])
	{
		j = 0;
		while (map[i][j])
		{
			if (map[i][j] != '\n' && is_walkable(map[i][j]))
			{
				if (is_invalid_neighbor(map, i - 1, j)
					|| is_invalid_neighbor(map, i + 1, j)
					|| is_invalid_neighbor(map, i, j - 1)
					|| is_invalid_neighbor(map, i, j + 1))
					return (error_msg("Map is not closed"));
			}
			j++;
		}
		i++;
	}
	return (0);
}

static int	line_has_content(char *line)
{
	int	j;

	j = 0;
	while (line[j])
	{
		if (line[j] != ' ' && line[j] != '\t' && line[j] != '\n')
			return (1);
		j++;
	}
	return (0);
}

int	validate_map(char **map)
{
	int	i;
	int	found_empty;

	if (check_allowed_chars(map))
		return (1);
	if (check_player(map))
		return (1);
	if (check_map_closed(map))
		return (1);
	i = 0;
	found_empty = 0;
	while (map[i])
	{
		if (!line_has_content(map[i]))
			found_empty = 1;
		else if (found_empty)
			return (error_msg("Invalid map: content after empty line"));
		i++;
	}
	return (0);
}

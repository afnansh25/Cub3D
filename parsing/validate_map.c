/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_map.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maram <maram@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/16 16:03:48 by maabdulr          #+#    #+#             */
/*   Updated: 2025/12/26 16:23:05 by maram            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	check_allowed_chars(char **map)
{
	int		i;
	int		j;
	char	c;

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
				continue ;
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

int	is_player(char c)
{
	return (c == 'N' || c == 'S' || c == 'E' || c == 'W');
}

int	check_player(char **map)
{
	int	i;
	int	j;
	int	count;

	i = 0;
	count = 0;
	while (map[i])
	{
		j = 0;
		while (map[i][j])
		{
			if (map[i][j] != '\n' && is_player(map[i][j]))
				count++;
			j++;
		}
		i++;
	}
	if (count != 1)
		return (error_msg("Invalid number of player start positions"));
	return (0);
}

int	is_invalid_neighbor(char **map, int row, int col)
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

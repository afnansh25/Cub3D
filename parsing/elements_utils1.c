/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   elements_utils1.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maram <maram@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 19:44:37 by maabdulr          #+#    #+#             */
/*   Updated: 2025/12/26 16:48:02 by maram            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	init_el(t_el_count *el)
{
	el->no = -1;
	el->so = -1;
	el->we = -1;
	el->ea = -1;
	el->f = -1;
	el->c = -1;
}

static int	check_element(int value, char *msg)
{
	if (value == -1)
	{
		error_msg(msg);
		return (0);
	}
	return (1);
}

int	all_elements_present(t_el_count *el)
{
	if (!check_element(el->no, "Missing NO texture"))
		return (0);
	if (!check_element(el->so, "Missing SO texture"))
		return (0);
	if (!check_element(el->we, "Missing WE texture"))
		return (0);
	if (!check_element(el->ea, "Missing EA texture"))
		return (0);
	if (!check_element(el->f, "Missing F (floor) color"))
		return (0);
	if (!check_element(el->c, "Missing C (ceiling) color"))
		return (0);
	return (1);
}

int	is_empty_line(char *line)
{
	int	i;

	i = 0;
	while (line[i])
	{
		if (line[i] != ' ' && line[i] != '\n' && line[i] != '\t')
			return (0);
		i++;
	}
	return (1);
}

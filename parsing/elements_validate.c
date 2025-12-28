/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   elements_validate.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maram <maram@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 19:33:26 by maabdulr          #+#    #+#             */
/*   Updated: 2025/12/26 16:50:48 by maram            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	is_duplicate(int type, t_el_count *el)
{
	if (type == EL_NO && el->no != -1)
		return (error_msg("Duplicate NO"));
	if (type == EL_SO && el->so != -1)
		return (error_msg("Duplicate SO"));
	if (type == EL_WE && el->we != -1)
		return (error_msg("Duplicate WE"));
	if (type == EL_EA && el->ea != -1)
		return (error_msg("Duplicate EA"));
	if (type == EL_F && el->f != -1)
		return (error_msg("Duplicate F"));
	if (type == EL_C && el->c != -1)
		return (error_msg("Duplicate C"));
	return (0);
}

int	process_element(int type, t_el_count *el)
{
	if (is_duplicate(type, el))
		return (1);
	if (type == EL_NO)
		el->no = 1;
	else if (type == EL_SO)
		el->so = 1;
	else if (type == EL_WE)
		el->we = 1;
	else if (type == EL_EA)
		el->ea = 1;
	else if (type == EL_F)
		el->f = 1;
	else if (type == EL_C)
		el->c = 1;
	return (0);
}

int	get_element_type(char *line, int i)
{
	if (!ft_strncmp(line + i, "NO ", 3))
		return (EL_NO);
	if (!ft_strncmp(line + i, "SO ", 3))
		return (EL_SO);
	if (!ft_strncmp(line + i, "WE ", 3))
		return (EL_WE);
	if (!ft_strncmp(line + i, "EA ", 3))
		return (EL_EA);
	if (!ft_strncmp(line + i, "F ", 2))
		return (EL_F);
	if (!ft_strncmp(line + i, "C ", 2))
		return (EL_C);
	return (-1);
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

char	*extract_texture_path(char *value)
{
	int		i;
	int		start;
	int		end;
	char	*path;

	i = 0;
	while (value[i] == ' ')
		i++;
	start = i;
	while (value[i] && value[i] != ' ' && value[i] != '\n')
		i++;
	end = i;
	path = malloc(sizeof(char) * (end - start + 1));
	if (!path)
		return (NULL);
	i = 0;
	while (start < end)
		path[i++] = value[start++];
	path[i] = '\0';
	return (path);
}

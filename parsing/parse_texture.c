/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_texture.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maram <maram@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/24 15:42:31 by maram             #+#    #+#             */
/*   Updated: 2025/12/24 16:57:28 by maram            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	skip_spaces_and_check_tabs(char *line, int *i)
{
	int	j;

	while (line[*i] == ' ')
		(*i)++;
	j = *i;
	while (line[j] && line[j] != '\n')
	{
		if (line[j] == '\t')
			return (error_msg("Invalid element Tab character"));
		j++;
	}
	return (0);
}

static int	handle_invalid_type(char *line, int i)
{
	if (line[i] == 'N' || line[i] == 'S'
		|| line[i] == 'W' || line[i] == 'E'
		|| line[i] == 'F' || line[i] == 'C')
		return (error_msg("Invalid element definition"));
	return (2);
}

static int	handle_texture(int type, char *line, int i, t_parse *p)
{
	char	*value;

	value = line + i + 3;
	if (parse_texture(value))
		return (1);
	if (type == EL_NO)
		p->tex_no = extract_texture_path(value);
	else if (type == EL_SO)
		p->tex_so = extract_texture_path(value);
	else if (type == EL_WE)
		p->tex_we = extract_texture_path(value);
	else if (type == EL_EA)
		p->tex_ea = extract_texture_path(value);
	if (!p->tex_no && !p->tex_so && !p->tex_we && !p->tex_ea)
		return (error_msg("Memory allocation failed"));
	return (0);
}

static int	handle_color(int type, char *line, int i, t_parse *p)
{
	char	*value;

	value = line + i + 2;
	if (type == EL_F)
		return (parse_color(value, &p->floor_color));
	return (parse_color(value, &p->ceiling_color));
}

int	process_line(char *line, t_parse *parser)
{
	int	i;
	int	type;

	i = 0;
	if (skip_spaces_and_check_tabs(line, &i))
		return (1);
	type = get_element_type(line, i);
	if (type == -1)
		return (handle_invalid_type(line, i));
	if (process_element(type, &parser->el))
		return (1);
	if (type >= EL_NO && type <= EL_EA)
		return (handle_texture(type, line, i, parser));
	if (type == EL_F || type == EL_C)
		return (handle_color(type, line, i, parser));
	return (0);
}

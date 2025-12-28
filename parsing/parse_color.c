/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_color.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maram <maram@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/24 16:07:17 by maram             #+#    #+#             */
/*   Updated: 2025/12/26 16:19:15 by maram            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	skip_spaces_tabs(char *value, int *i)
{
	while (value[*i] == ' ' || value[*i] == '\t')
		(*i)++;
}

static int	parse_rgb_number(char *s, int *i, int *value)
{
	int	num;

	num = 0;
	if (!ft_isdigit(s[*i]))
		return (error_msg("Invalid color format"));
	while (ft_isdigit(s[*i]))
	{
		num = num * 10 + (s[*i] - '0');
		(*i)++;
	}
	if (num < 0 || num > 255)
		return (error_msg("Color value out of range"));
	*value = num;
	return (0);
}

static int	parse_rgb_and_comma(char *value, int *i, int *out)
{
	if (parse_rgb_number(value, i, out))
		return (1);
	skip_spaces_tabs(value, i);
	if (value[(*i)++] != ',')
		return (error_msg("Invalid color format"));
	skip_spaces_tabs(value, i);
	return (0);
}

static int	check_color_trailing(char *value, int i)
{
	if (value[i] != '\0' && value[i] != '\n')
		return (error_msg("Invalid color format"));
	return (0);
}

int	parse_color(char *value, int *out_color)
{
	int	i;
	int	r;
	int	g;
	int	b;

	i = 0;
	skip_spaces_tabs(value, &i);
	if (value[i] == '\0')
		return (error_msg("Empty color value"));
	if (parse_rgb_and_comma(value, &i, &r))
		return (1);
	if (parse_rgb_and_comma(value, &i, &g))
		return (1);
	if (parse_rgb_number(value, &i, &b))
		return (1);
	skip_spaces_tabs(value, &i);
	if (check_color_trailing(value, i))
		return (1);
	*out_color = (r << 16) | (g << 8) | b;
	return (0);
}

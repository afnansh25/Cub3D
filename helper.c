/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helper.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maram <maram@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 19:27:08 by maabdulr          #+#    #+#             */
/*   Updated: 2025/12/26 16:17:25 by maram            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	error_msg(char *msg)
{
	printf("Error\n%s\n", msg);
	return (1);
}

int	free_textures(t_parse *parser)
{
	if (parser->tex_no)
		free(parser->tex_no);
	if (parser->tex_so)
		free(parser->tex_so);
	if (parser->tex_we)
		free(parser->tex_we);
	if (parser->tex_ea)
		free(parser->tex_ea);
	parser->tex_no = NULL;
	parser->tex_so = NULL;
	parser->tex_we = NULL;
	parser->tex_ea = NULL;
	return (1);
}

void	free_map(char **array)
{
	int	i;

	if (!array)
		return ;
	i = 0;
	while (array[i])
	{
		free(array[i]);
		i++;
	}
	free(array);
}

void	cleanup_parser(t_parse *parser)
{
	free_textures(parser);
	free_map(parser->map.map);
}

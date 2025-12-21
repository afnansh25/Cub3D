/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   elements.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maabdulr <maabdulr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 19:31:26 by maabdulr          #+#    #+#             */
/*   Updated: 2025/12/21 19:14:32 by maabdulr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void init_el(t_el_count *el)
{
    el->no = -1;
    el->so = -1;
    el->we = -1;
    el->ea = -1;
    el->f = -1;
    el->c = -1;
}

/* Modified to show specific error messages for each missing element
 * Previously returned silently, now tells user exactly what's missing */
int all_elements_present(t_el_count *el)
{
    if (el->no == -1)
    {
        error_msg("Missing NO texture");
        return (0);
    }
    if (el->so == -1)
    {
        error_msg("Missing SO texture");
        return (0);
    }
    if (el->we == -1)
    {
        error_msg("Missing WE texture");
        return (0);
    }
    if (el->ea == -1)
    {
        error_msg("Missing EA texture");
        return (0);
    }
    if (el->f == -1)
    {
        error_msg("Missing F (floor) color");
        return (0);
    }
    if (el->c == -1)
    {
        error_msg("Missing C (ceiling) color");
        return (0);
    }
    return (1);
}

int is_empty_line(char *line)
{
    int i;

    i = 0;
    while (line[i])
    {
        if (line[i] != ' ' && line[i] != '\n' && line[i] != '\t')
            return (0);
        i++;
    }
    return (1);
}

int parse_elements(int fd, t_parse *parser)
{
    char    *line;
    int     ret;

    init_el(&parser->el);
    parser->tex_no = NULL;
    parser->tex_so = NULL;
    parser->tex_we = NULL;
    parser->tex_ea = NULL;
    line = get_next_line(fd);
    while (line)
    {
        if (is_empty_line(line))
        {
            free(line);
            line = get_next_line(fd);
            continue;
        }
        ret = process_line(line, parser);
        if (ret == 1)
        {
            free(line);
            /* Drain get_next_line's static buffer to prevent memory leaks
             * This ensures the static variable is cleaned up on error paths */
            while ((line = get_next_line(fd)))
                free(line);
            return (free_textures(parser));
        }
        if (ret == 2)
        {
            free(line);
            if (!all_elements_present(&parser->el))
            {
                /* Drain remaining lines to clean up get_next_line's static buffer */
                while ((line = get_next_line(fd)))
                    free(line);
                return (free_textures(parser));
            }
            break;
        }
        free(line);
        line = get_next_line(fd);
    }
    if (!all_elements_present(&parser->el))
    {
        /* Clean up get_next_line's static buffer when elements are incomplete */
        while ((line = get_next_line(fd)))
            free(line);
        return (free_textures(parser));
    }
    return (0);
}


/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_textures_bis.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ibouhlel <ibouhlel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/12 13:10:11 by ibouhlel          #+#    #+#             */
/*   Updated: 2024/12/17 10:45:20 by ibouhlel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

char	**put_colors(char *content)
{
	char	**colors;
	char	*tmp;

	tmp = NULL;
	colors = ft_split(&content[2], ',');
	if (!colors)
		return (ft_printe("Malloc failed."), NULL);
	tmp = colors[2];
	colors[2] = ft_substr(colors[2], 0, ft_strlen(colors[2]) - 1);
	if (!colors)
		return (free(tmp), ft_printe("Malloc failed."), NULL);
	free(tmp);
	if (!verif_fc(colors))
		return (clear_tab(colors), ft_printe("verif failed."), NULL);
	return (colors);
}

bool	put_textures_bis(char *content, t_data *data, int *count)
{
	if (ft_strncmp(content, "EA ", 3) == 0)
	{
		data->img.east = ft_substr(content, 3, ft_strlen(content) - 4);
		if (!data->img.east)
			return (ft_printe("Malloc failed. (img.eat)"), false);
		(*count)++;
	}
	else if (ft_strncmp(content, "C ", 2) == 0)
	{
		data->img.roof = put_colors(content);
		if (!data->img.roof)
			return (false);
		(*count)++;
	}
	else if (ft_strncmp(content, "F ", 2) == 0)
	{
		data->img.floor = put_colors(content);
		if (!data->img.floor)
			return (false);
		(*count)++;
	}
	return (true);
}

int	put_textures(char *content, t_data *data, int *count)
{
	if (ft_strncmp(content, "NO ", 3) == 0)
	{
		data->img.nord = ft_substr(content, 3, ft_strlen(content) - 4);
		if (!data->img.nord)
			return (ft_printe("Malloc failed. (img.nord)"), false);
		(*count)++;
	}
	else if (ft_strncmp(content, "SO ", 3) == 0)
	{
		data->img.south = ft_substr(content, 3, ft_strlen(content) - 4);
		if (!data->img.south)
			return (ft_printe("Malloc failed. (img.south)"), false);
		(*count)++;
	}
	else if (ft_strncmp(content, "WE ", 3) == 0)
	{
		data->img.west = ft_substr(content, 3, ft_strlen(content) - 4);
		if (!data->img.west)
			return (ft_printe("Malloc failed. (img.west)"), false);
		(*count)++;
	}
	return (put_textures_bis(content, data, count));
}

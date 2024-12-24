/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_textures.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ibouhlel <ibouhlel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/11 12:45:31 by ibouhlel          #+#    #+#             */
/*   Updated: 2024/12/15 14:26:31 by ibouhlel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

bool	count_textures(char **content, t_data *data)
{
	int	i;

	i = 0;
	while (content[i])
	{
		if (ft_strncmp(content[i], "NO ", 3) == 0)
			data->img.num.nord++;
		else if (ft_strncmp(content[i], "SO ", 3) == 0)
			data->img.num.south++;
		else if (ft_strncmp(content[i], "WE ", 3) == 0)
			data->img.num.west++;
		else if (ft_strncmp(content[i], "EA ", 3) == 0)
			data->img.num.east++;
		else if (ft_strncmp(content[i], "C ", 2) == 0)
			data->img.num.roof++;
		else if (ft_strncmp(content[i], "F ", 2) == 0)
			data->img.num.floor++;
		i++;
	}
	if (data->img.num.nord != 1 || data->img.num.south != 1
		|| data->img.num.west != 1 || data->img.num.east != 1
		|| data->img.num.roof != 1 || data->img.num.floor != 1)
		return (ft_printe("Something wrong."), false);
	return (true);
}

bool	verif_textures_bis(char *s1, char *s2, bool texture)
{
	if (ft_strcmp(s1, s2) == 0)
		return (ft_printe("WHO IS MY TEXTURE ????"), false);
	if (texture == true)
	{
		if (!ft_extension(s1, ".xpm\n"))
			return (false);
	}
	else
		return (true);
	return (true);
}

bool	verif_textures(char **content)
{
	int		i;
	bool	verif;

	verif = true;
	i = 0;
	while (content[i])
	{
		if (ft_strncmp(content[i], "NO ", 3) == 0)
			verif = verif_textures_bis(content[i], "NO \n", true);
		else if (ft_strncmp(content[i], "SO ", 3) == 0)
			verif = verif_textures_bis(content[i], "SO \n", true);
		else if (ft_strncmp(content[i], "WE ", 3) == 0)
			verif = verif_textures_bis(content[i], "WE \n", true);
		else if (ft_strncmp(content[i], "EA ", 3) == 0)
			verif = verif_textures_bis(content[i], "EA \n", true);
		else if (ft_strncmp(content[i], "C ", 2) == 0)
			verif = verif_textures_bis(content[i], "C \n", false);
		else if (ft_strncmp(content[i], "F ", 2) == 0)
			verif = verif_textures_bis(content[i], "F \n", false);
		if (verif == false)
			return (false);
		i++;
	}
	return (true);
}

int	take_textures(char **content, t_data *data)
{
	int		i;
	int		count;

	count = 0;
	i = 0;
	while (content[i] && count < 6)
	{
		while (!is_textures(content[i]))
		{
			if (!verif_line(content[i]))
				return (ft_printe("line empty is not empty."), -1);
			i++;
		}
		if (is_textures(content[i]))
		{
			if (!put_textures(content[i], data, &count))
				return (-1);
		}
		i++;
	}
	return (i);
}

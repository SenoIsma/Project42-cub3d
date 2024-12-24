/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ibouhlel <ibouhlel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/11 09:49:43 by ibouhlel          #+#    #+#             */
/*   Updated: 2024/12/20 19:59:45 by ibouhlel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

bool	verif_fc(char **array)
{
	int	i;
	int	j;

	j = 0;
	while (array[j])
		j++;
	if (j != 3)
		return (false);
	i = 0;
	while (i < 3)
	{
		if (ft_strcmp(array[i], "") == 0)
			return (false);
		if (!is_valid_number(array[i]))
			return (false);
		i++;
	}
	return (true);
}

char	**take_file(char *file)
{
	int		i;
	char	**content;
	int		fd;
	char	*line;

	i = count_line(file);
	if (i == -1)
		return (NULL);
	content = malloc(sizeof(char *) * (i + 1));
	if (!content)
		return (ft_printe("Malloc failed. (take_file)"), NULL);
	fd = open(file, O_RDONLY);
	if (fd == -1)
		return (perror("Error"), NULL);
	i = 0;
	line = get_next_line(fd);
	while (line)
	{
		content[i] = line;
		line = get_next_line(fd);
		i++;
	}
	content[i] = NULL;
	close(fd);
	return (content);
}

bool	syntax_map(char **map)
{
	int	i;
	int	j;

	i = 0;
	while (map[i])
	{
		j = 0;
		while (map[i][j])
		{
			if (!is_map(map[i][j]) && map[i][j] != '\n')
				return (ft_printe("verif_map failed. (syntax)"), false);
			j++;
		}
		i++;
	}
	return (true);
}

bool	verif_map(t_data *data)
{
	if (!syntax_map(data->map))
		return (false);
	if (!is_player_correct(data->map))
		return (ft_printe("verif_map failed. (player)"), false);
	if (!map_close(data))
		return (false);
	return (true);
}

int	parsing(char *file, t_data *data)
{
	char	**content;
	int		i;

	i = 0;
	content = take_file(file);
	if (!content)
		return (EXIT_FAILURE);
	if (!count_textures(content, data))
		return (clear_tab(content), EXIT_FAILURE);
	if (!verif_textures(content))
		return (clear_tab(content), EXIT_FAILURE);
	i = take_textures(content, data);
	if (i == -1)
		return (clear_tab(content), ft_clean(data), EXIT_FAILURE);
	if (!take_map(content, data, i))
		return (clear_tab(content), ft_clean(data), EXIT_FAILURE);
	if (!verif_map(data))
		return (ft_clean(data), EXIT_FAILURE);
	return (EXIT_SUCCESS);
}

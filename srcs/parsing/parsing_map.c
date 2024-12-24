/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_map.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ibouhlel <ibouhlel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/11 12:44:30 by ibouhlel          #+#    #+#             */
/*   Updated: 2024/12/17 10:17:43 by ibouhlel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	go_to_map(char **content, int i)
{
	int	y;
	int	is_valid;

	is_valid = 1;
	while (content[i])
	{
		y = 0;
		while (content[i][y])
		{
			if (!is_whitespace(content[i][y]) && !is_map(content[i][y]))
			{
				is_valid = 0;
				break ;
			}
			y++;
		}
		if (!is_valid)
			return (ft_printe("Unexpected character before the map."), -1);
		if (ft_strchr(content[i], '1') || ft_strchr(content[i], '0')
			|| ft_strchr(content[i], 'N') || ft_strchr(content[i], 'S')
			|| ft_strchr(content[i], 'E') || ft_strchr(content[i], 'W'))
			break ;
		i++;
	}
	return (i);
}

bool	take_map_bis(int i, char **content, t_data *data)
{
	int	j;
	int	k;

	j = 0;
	k = 0;
	while (content[i])
	{
		j = 0;
		while (content[i][j])
		{
			if (content[i][j] == ' ')
				content[i][j] = '1';
			j++;
		}
		data->map[k] = ft_strdup(content[i]);
		if (!data->map[k])
			return (ft_printe("Malloc failed. (data->map[k])"), false);
		k++;
		i++;
	}
	data->map[k] = NULL;
	return (true);
}

bool	take_map(char **content, t_data *data, int i)
{
	int	mapheight;
	int	j;

	mapheight = 0;
	i = go_to_map(content, i);
	if (i == -1)
		return (false);
	j = i;
	while (content[j])
	{
		mapheight++;
		j++;
	}
	data->map = malloc(sizeof(char *) * (mapheight + 1));
	if (!data->map)
		return (ft_printe("Malloc failed. (data->map)"), false);
	if (!take_map_bis(i, content, data))
		return (false);
	return (clear_tab(content), true);
}

bool	is_player_correct(char **map)
{
	int	player_count;
	int	j;
	int	i;

	i = 0;
	player_count = 0;
	while (map[i] != NULL)
	{
		j = 0;
		while (map[i][j])
		{
			if (map[i][j] == 'N' || map[i][j] == 'S' || map[i][j] == 'E'
				|| map[i][j] == 'W')
				player_count++;
			j++;
		}
		i++;
	}
	if (player_count != 1)
		return (false);
	return (true);
}

void	check_map(char **tmp, t_pos_texture begin, t_data *data)
{
	if (tmp[begin.y][begin.x] == '1' || tmp[begin.y][begin.x] == 'V')
		return ;
	if (tmp[begin.y][begin.x] == '2')
	{
		ft_clean(data);
		clear_tab(tmp);
		ft_printe("verif_map failed. (check_map)");
		exit(EXIT_FAILURE);
	}
	tmp[begin.y][begin.x] = 'V';
	check_map(tmp, (t_pos_texture){begin.x + 1, begin.y}, data);
	check_map(tmp, (t_pos_texture){begin.x - 1, begin.y}, data);
	check_map(tmp, (t_pos_texture){begin.x, begin.y + 1}, data);
	check_map(tmp, (t_pos_texture){begin.x, begin.y - 1}, data);
}

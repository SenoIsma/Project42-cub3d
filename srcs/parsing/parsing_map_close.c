/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_map_close.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ibouhlel <ibouhlel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/12 12:18:27 by ibouhlel          #+#    #+#             */
/*   Updated: 2024/12/19 12:38:31 by ibouhlel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static char	**malloc_map(int map_height, int max)
{
	int		i;
	char	**map;

	map = malloc(sizeof(char *) * (map_height + 1));
	if (!map)
		return (ft_printe("malloc failed. (tmp_map)"), NULL);
	i = 0;
	while (i < map_height)
	{
		map[i] = malloc(sizeof(char) * (max + 2));
		if (!map[i])
			return (clear_tab(map), NULL);
		i++;
	}
	map[i] = NULL;
	return (map);
}

static void	full_two(char **tmp_map, int max)
{
	int	i;
	int	j;

	i = 0;
	while (tmp_map[i])
	{
		j = 0;
		while (j < max + 1)
		{
			tmp_map[i][j] = '2';
			j++;
		}
		tmp_map[i][j] = '\0';
		i++;
	}
}

static void	put_map(char **tmp_map, t_data *data)
{
	int	i;
	int	j;

	i = 1;
	j = 1;
	while (data->map[i - 1])
	{
		j = 1;
		while (data->map[i - 1][j - 1] && data->map[i - 1][j - 1] != '\n')
		{
			tmp_map[i][j] = data->map[i - 1][j - 1];
			j++;
		}
		i++;
	}
}

static void	take_player(char **tmp_map, t_data *data)
{
	int	i;
	int	j;

	i = 0;
	while (tmp_map[i])
	{
		j = 0;
		while (tmp_map[i][j])
		{
			if (tmp_map[i][j] == 'N' || tmp_map[i][j] == 'S'
				|| tmp_map[i][j] == 'E' || tmp_map[i][j] == 'W')
			{
				data->player.direction = tmp_map[i][j];
				data->player.pos = (t_pos){j - 1 + 0.5, i - 1 + 0.5};
				break ;
			}
			j++;
		}
		i++;
	}
}

bool	map_close(t_data *data)
{
	int				i;
	int				max;
	int				map_height;
	char			**tmp_map;
	t_pos_texture	check;

	i = 0;
	max = ft_strlen(data->map[i]);
	while (data->map[i])
	{
		if ((int)ft_strlen(data->map[i]) > max)
			max = ft_strlen(data->map[i]);
		i++;
	}
	map_height = i + 2;
	tmp_map = malloc_map(map_height, max);
	if (!tmp_map)
		return (ft_printe("Malloc failed. (tmp_map[i])"), false);
	full_two(tmp_map, max);
	put_map(tmp_map, data);
	take_player(tmp_map, data);
	check = (t_pos_texture){data->player.pos.x, data->player.pos.y};
	check_map(tmp_map, check, data);
	clear_tab(tmp_map);
	return (true);
}

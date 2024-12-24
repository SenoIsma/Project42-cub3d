/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input_bis.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ibouhlel <ibouhlel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/20 20:38:47 by ibouhlel          #+#    #+#             */
/*   Updated: 2024/12/20 20:39:16 by ibouhlel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	is_valid_move(t_data *data, double new_x, double new_y)
{
	int	map_x;
	int	map_y;

	map_x = (int)new_x;
	map_y = (int)new_y;
	if (data->map[map_y][map_x] == '1')
		return (0);
	if (data->map[(int)(new_y - 0.1)][map_x] == '1')
		return (0);
	if (data->map[(int)(new_y + 0.1)][map_x] == '1')
		return (0);
	if (data->map[map_y][(int)(new_x - 0.1)] == '1')
		return (0);
	if (data->map[map_y][(int)(new_x + 0.1)] == '1')
		return (0);
	return (1);
}

void	move_up_and_down(t_data *data)
{
	double	new_x;
	double	new_y;

	if (data->keys[XK_w])
	{
		new_x = data->player.pos.x + data->player.dir.x * 0.02;
		new_y = data->player.pos.y + data->player.dir.y * 0.02;
		if (is_valid_move(data, new_x, data->player.pos.y))
			data->player.pos.x = new_x;
		if (is_valid_move(data, data->player.pos.x, new_y))
			data->player.pos.y = new_y;
	}
	if (data->keys[XK_s])
	{
		new_x = data->player.pos.x - data->player.dir.x * 0.02;
		new_y = data->player.pos.y - data->player.dir.y * 0.02;
		if (is_valid_move(data, new_x, data->player.pos.y))
			data->player.pos.x = new_x;
		if (is_valid_move(data, data->player.pos.x, new_y))
			data->player.pos.y = new_y;
	}
	mlx_clear_window(data->mlx.ptr, data->mlx.win);
	start_game(data);
}

void	move_right_and_left(t_data *data)
{
	double	new_x;
	double	new_y;

	if (data->keys[XK_a])
	{
		new_x = data->player.pos.x - data->player.plane.x * 0.02;
		new_y = data->player.pos.y - data->player.plane.y * 0.02;
		if (is_valid_move(data, new_x, data->player.pos.y))
			data->player.pos.x = new_x;
		if (is_valid_move(data, data->player.pos.x, new_y))
			data->player.pos.y = new_y;
	}
	if (data->keys[XK_d])
	{
		new_x = data->player.pos.x + data->player.plane.x * 0.02;
		new_y = data->player.pos.y + data->player.plane.y * 0.02;
		if (is_valid_move(data, new_x, data->player.pos.y))
			data->player.pos.x = new_x;
		if (is_valid_move(data, data->player.pos.x, new_y))
			data->player.pos.y = new_y;
	}
	mlx_clear_window(data->mlx.ptr, data->mlx.win);
	start_game(data);
}

static void	turn_norm(double angle, double dir_x, double plane_x, t_data *data)
{
	data->player.dir.x = \
	data->player.dir.x * cos(angle) - data->player.dir.y * sin(angle);
	data->player.dir.y = dir_x * sin(angle) + data->player.dir.y * cos(angle);
	data->player.plane.x = \
	data->player.plane.x * cos(angle) - data->player.plane.y * sin(angle);
	data->player.plane.y = \
	plane_x * sin(angle) + data->player.plane.y * cos(angle);
}

void	turn_right_and_left(t_data *data)
{
	double	dir_x;
	double	plane_x;

	dir_x = data->player.dir.x;
	plane_x = data->player.plane.x;
	if (data->keys[XK_Left])
		turn_norm(-0.02, dir_x, plane_x, data);
	if (data->keys[XK_Right])
		turn_norm(0.02, dir_x, plane_x, data);
	mlx_clear_window(data->mlx.ptr, data->mlx.win);
	start_game(data);
}

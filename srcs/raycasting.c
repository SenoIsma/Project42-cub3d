/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ibouhlel <ibouhlel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/19 10:17:35 by ibouhlel          #+#    #+#             */
/*   Updated: 2024/12/21 21:51:35 by ibouhlel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	take_dir(t_data *data)
{
	if (data->player.direction == 'N')
	{
		data->player.dir = (t_pos){.x = 0, .y = -1};
		data->player.plane = (t_pos){.x = 0.66, .y = 0};
	}
	else if (data->player.direction == 'S')
	{
		data->player.dir = (t_pos){.x = 0, .y = 1};
		data->player.plane = (t_pos){.x = -0.66, .y = 0};
	}
	else if (data->player.direction == 'E')
	{
		data->player.dir = (t_pos){.x = 1, .y = 0};
		data->player.plane = (t_pos){.x = 0, .y = 0.66};
	}
	else if (data->player.direction == 'W')
	{
		data->player.dir = (t_pos){.x = -1, .y = 0};
		data->player.plane = (t_pos){.x = 0, .y = -0.66};
	}
}

void	step_info(t_data *data)
{
	if (data->rcast.ray_dir.x < 0)
	{
		data->rcast.step.x = -1;
		data->rcast.side_dist.x = (data->player.pos.x - \
		data->rcast.map.x) * data->rcast.delta_dist.x;
	}
	else
	{
		data->rcast.step.x = 1;
		data->rcast.side_dist.x = (data->rcast.map.x + 1.0 - \
		data->player.pos.x) * data->rcast.delta_dist.x;
	}
	if (data->rcast.ray_dir.y < 0)
	{
		data->rcast.step.y = -1;
		data->rcast.side_dist.y = (data->player.pos.y - \
		data->rcast.map.y) * data->rcast.delta_dist.y;
	}
	else
	{
		data->rcast.step.y = 1;
		data->rcast.side_dist.y = (data->rcast.map.y + 1.0 - \
		data->player.pos.y) * data->rcast.delta_dist.y;
	}
}

int	loop_touch_wall(t_data *data)
{
	int	side;

	while (1)
	{
		if (data->rcast.side_dist.x < data->rcast.side_dist.y)
		{
			data->rcast.side_dist.x += data->rcast.delta_dist.x;
			data->rcast.map.x += data->rcast.step.x;
			side = 0;
		}
		else
		{
			data->rcast.side_dist.y += data->rcast.delta_dist.y;
			data->rcast.map.y += data->rcast.step.y;
			side = 1;
		}
		if (data->map[data->rcast.map.y][data->rcast.map.x] == '1')
			break ;
	}
	return (side);
}

void	drawing_time(t_data *data, t_img_info draw, int x)
{
	int	y;

	y = draw.start;
	while (y <= draw.end)
	{
		draw.texy = (int)draw.texpos % data->mlx.texture_height;
		draw.texpos += draw.step;
		draw.color = data->mlx.textures_data[draw.index] \
		[draw.texy * data->mlx.texture_width + draw.tex_x];
		my_mlx_pixel_put(data, x, y, draw.color);
		y++;
	}
	draw_vertical_line(x, 0, draw.start - 1, data);
	draw_vertical_line(x, draw.end + 1, HEIGHT - 1, data);
}

void	emplacement(t_img_info *draw, t_data *data, int side)
{
	if (draw->start < 0)
		draw->start = 0;
	draw->end = draw->lineheight / 2 + HEIGHT / 2;
	if (draw->end >= HEIGHT)
		draw->end = HEIGHT - 1;
	if (side == 0)
		draw->wallx = \
		data->player.pos.y + draw->perpwalldist * data->rcast.ray_dir.y;
	else
		draw->wallx = \
		data->player.pos.x + draw->perpwalldist * data->rcast.ray_dir.x;
}

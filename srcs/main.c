/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ibouhlel <ibouhlel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/04 11:51:40 by ibouhlel          #+#    #+#             */
/*   Updated: 2024/12/21 21:53:07 by ibouhlel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	close_window(void *param)
{
	t_data	*data;

	data = (t_data *)param;
	ft_clean(data);
	exit(EXIT_SUCCESS);
}

void	draw_vertical_line(int x, int start, int end, t_data *data)
{
	int	y;
	int	color;

	if (start != 0)
		color = data->mlx.color_floor;
	else
		color = data->mlx.color_roof;
	y = start;
	while (y <= end)
	{
		my_mlx_pixel_put(data, x, y, color);
		y++;
	}
}

void	print_screen(t_data *data, int x, int side)
{
	t_img_info	draw;

	if (side == 0)
		draw.perpwalldist = (data->rcast.map.x - data->player.pos.x + \
		(1 - data->rcast.step.x) / 2) / data->rcast.ray_dir.x;
	else
		draw.perpwalldist = (data->rcast.map.y - data->player.pos.y + \
		(1 - data->rcast.step.y) / 2) / data->rcast.ray_dir.y;
	draw.lineheight = (int)(HEIGHT / draw.perpwalldist);
	draw.start = -draw.lineheight / 2 + HEIGHT / 2;
	emplacement(&draw, data, side);
	draw.wallx -= floor(draw.wallx);
	draw.tex_x = (int)(draw.wallx * (double)data->mlx.texture_width);
	if (side == 0 && data->rcast.ray_dir.x > 0)
		draw.tex_x = data->mlx.texture_width - draw.tex_x - 1;
	if (side == 1 && data->rcast.ray_dir.y < 0)
		draw.tex_x = data->mlx.texture_width - draw.tex_x - 1;
	draw.index = choose_texture(data, side);
	draw.step = 1.0 * data->mlx.texture_height / draw.lineheight;
	draw.texpos = (draw.start - HEIGHT / 2 + draw.lineheight / 2) * draw.step;
	drawing_time(data, draw, x);
}

int	start_game(t_data *data)
{
	int	x;
	int	side;

	x = 0;
	while (x < WIDTH)
	{
		data->rcast.camera = 2 * x / (double)WIDTH - 1;
		data->rcast.ray_dir.x = \
		data->player.dir.x + data->player.plane.x * data->rcast.camera;
		data->rcast.ray_dir.y = \
		data->player.dir.y + data->player.plane.y * data->rcast.camera;
		data->rcast.map = \
		(t_pos_texture){(int)data->player.pos.x, (int)data->player.pos.y};
		data->rcast.delta_dist.x = fabs(1 / data->rcast.ray_dir.x);
		data->rcast.delta_dist.y = fabs(1 / data->rcast.ray_dir.y);
		step_info(data);
		side = loop_touch_wall(data);
		print_screen(data, x, side);
		x++;
	}
	mlx_put_image_to_window(data->mlx.ptr, data->mlx.win, data->mlx.img, 0, 0);
	return (EXIT_SUCCESS);
}

int	main(int argc, char **argv)
{
	t_data	data;

	ft_bzero(&data, sizeof(t_data));
	if (argc != 2)
		return (ft_printe("Wrong number of argument(s)."), EXIT_FAILURE);
	if (!ft_extension(argv[1], ".cub"))
		return (ft_clean(&data), EXIT_FAILURE);
	if (parsing(argv[1], &data) == EXIT_FAILURE)
		return (EXIT_FAILURE);
	if (ft_init_mlx(&data) == EXIT_FAILURE)
		return (EXIT_FAILURE);
	if (start_game(&data) == EXIT_FAILURE)
		return (ft_clean(&data), EXIT_FAILURE);
	mlx_hook(data.mlx.win, 2, 1L << 0, key_press, &data);
	mlx_hook(data.mlx.win, 3, 1L << 1, key_release, &data);
	mlx_loop_hook(data.mlx.ptr, handle_movement, &data);
	mlx_hook(data.mlx.win, 17, 0, close_window, &data);
	mlx_loop(data.mlx.ptr);
	return (ft_clean(&data), EXIT_SUCCESS);
}

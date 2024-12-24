/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_mlx.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ibouhlel <ibouhlel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/20 18:55:38 by ibouhlel          #+#    #+#             */
/*   Updated: 2024/12/20 20:10:36 by ibouhlel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	my_mlx_pixel_put(t_data *data, int x, int y, int color)
{
	char	*dst;

	if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
		return ;
	dst = data->mlx.addr + (y * data->mlx.line_len + x * (data->mlx.bpp / 8));
	*(unsigned int *)dst = color;
}

static void	make_colors(t_data *data)
{
	data->mlx.color_floor = (ft_atoi(data->img.floor[0]) << 16) | \
	(ft_atoi(data->img.floor[1]) << 8) | ft_atoi(data->img.floor[2]);
	data->mlx.color_roof = (ft_atoi(data->img.roof[0]) << 16) | \
	(ft_atoi(data->img.roof[1]) << 8) | ft_atoi(data->img.roof[2]);
}

static bool	take_img_bis(t_data *data)
{
	data->mlx.textures[EAST] = mlx_xpm_file_to_image(data->mlx.ptr, \
	data->img.east, &data->mlx.texture_width, &data->mlx.texture_height);
	if (!data->mlx.textures[EAST])
		return (ft_printe("mlx textures. (take_img)"), false);
	data->mlx.textures_data[EAST] = \
	(int *)mlx_get_data_addr(data->mlx.textures[EAST], \
	&data->mlx.bpp, &data->mlx.line_len, &data->mlx.endian);
	if (!data->mlx.textures_data[EAST])
		return (ft_printe("mlx textures. (take_img)"), false);
	data->mlx.textures[WEST] = mlx_xpm_file_to_image(data->mlx.ptr, \
	data->img.west, &data->mlx.texture_width, &data->mlx.texture_height);
	if (!data->mlx.textures[WEST])
		return (ft_printe("mlx textures. (take_img)"), false);
	data->mlx.textures_data[WEST] = \
	(int *)mlx_get_data_addr(data->mlx.textures[WEST], \
	&data->mlx.bpp, &data->mlx.line_len, &data->mlx.endian);
	if (!data->mlx.textures_data[WEST])
		return (ft_printe("mlx textures. (take_img)"), false);
	return (true);
}

static bool	take_img(t_data *data)
{
	data->mlx.textures[NORTH] = mlx_xpm_file_to_image(data->mlx.ptr, \
	data->img.nord, &data->mlx.texture_width, &data->mlx.texture_height);
	if (!data->mlx.textures[NORTH])
		return (ft_printe("mlx textures. (take_img)"), false);
	data->mlx.textures_data[NORTH] = \
	(int *)mlx_get_data_addr(data->mlx.textures[NORTH], \
	&data->mlx.bpp, &data->mlx.line_len, &data->mlx.endian);
	if (!data->mlx.textures_data[NORTH])
		return (ft_printe("mlx textures. (take_img)"), false);
	data->mlx.textures[SOUTH] = mlx_xpm_file_to_image(data->mlx.ptr, \
	data->img.south, &data->mlx.texture_width, &data->mlx.texture_height);
	if (!data->mlx.textures[SOUTH])
		return (ft_printe("mlx textures. (take_img)"), false);
	data->mlx.textures_data[SOUTH] = \
	(int *)mlx_get_data_addr(data->mlx.textures[SOUTH], \
	&data->mlx.bpp, &data->mlx.line_len, &data->mlx.endian);
	if (!data->mlx.textures_data[SOUTH])
		return (ft_printe("mlx textures. (take_img)"), false);
	if (!take_img_bis(data))
		return (false);
	return (true);
}

int	ft_init_mlx(t_data *data)
{
	data->mlx.ptr = mlx_init();
	if (!data->mlx.ptr)
		return (ft_printe("MLX failed. (mlx_ptr)"), EXIT_FAILURE);
	take_dir(data);
	make_colors(data);
	if (!take_img(data))
		return (ft_clean(data), EXIT_FAILURE);
	data->mlx.win = mlx_new_window(data->mlx.ptr, WIDTH, HEIGHT, "Cub3D");
	if (!data->mlx.win)
	{
		free(data->mlx.ptr);
		data->mlx.ptr = NULL;
		return (ft_printe("MLX failed. (mlx_win)"), EXIT_FAILURE);
	}
	data->mlx.img = mlx_new_image(data->mlx.ptr, WIDTH, HEIGHT);
	if (!data->mlx.img)
		return (ft_printe("MLX failed. (mlx_img)"), EXIT_FAILURE);
	data->mlx.addr = mlx_get_data_addr(data->mlx.img, \
	&data->mlx.bpp, &data->mlx.line_len, &data->mlx.endian);
	if (!data->mlx.addr)
		return (ft_printe("MLX failed. (mlx_get_data_addr)"), EXIT_FAILURE);
	return (EXIT_SUCCESS);
}

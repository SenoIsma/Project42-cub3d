/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ibouhlel <ibouhlel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/10 14:28:31 by ibouhlel          #+#    #+#             */
/*   Updated: 2024/12/20 20:02:14 by ibouhlel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	ft_printe(char *str)
{
	write(2, "Error : ", 9);
	write(2, str, ft_strlen(str));
	write(2, "\n", 1);
}

void	ft_free(void *ptr)
{
	if (ptr)
	{
		free(ptr);
		ptr = NULL;
	}
}

void	clear_tab(char **tab)
{
	int	i;

	i = 0;
	while (tab[i])
	{
		ft_free(tab[i]);
		i++;
	}
	free(tab);
	tab = NULL;
}

void	ft_clean_mlx(t_data *data)
{
	if (data->mlx.textures[NORTH])
		mlx_destroy_image(data->mlx.ptr, data->mlx.textures[NORTH]);
	if (data->mlx.textures[SOUTH])
		mlx_destroy_image(data->mlx.ptr, data->mlx.textures[SOUTH]);
	if (data->mlx.textures[WEST])
		mlx_destroy_image(data->mlx.ptr, data->mlx.textures[WEST]);
	if (data->mlx.textures[EAST])
		mlx_destroy_image(data->mlx.ptr, data->mlx.textures[EAST]);
	if (data->mlx.img)
		mlx_destroy_image(data->mlx.ptr, data->mlx.img);
	if (data->mlx.win)
	{
		mlx_destroy_window(data->mlx.ptr, data->mlx.win);
		data->mlx.win = NULL;
	}
	if (data->mlx.ptr)
	{
		mlx_destroy_display(data->mlx.ptr);
		free(data->mlx.ptr);
		data->mlx.ptr = NULL;
	}
}

void	ft_clean(t_data *data)
{
	ft_clean_mlx(data);
	if (data->img.east)
		ft_free(data->img.east);
	if (data->img.nord)
		ft_free(data->img.nord);
	if (data->img.south)
		ft_free(data->img.south);
	if (data->img.west)
		ft_free(data->img.west);
	if (data->img.roof)
		clear_tab(data->img.roof);
	if (data->img.floor)
		clear_tab(data->img.floor);
	if (data->map)
		clear_tab(data->map);
}

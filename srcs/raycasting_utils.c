/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ibouhlel <ibouhlel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/20 20:45:57 by ibouhlel          #+#    #+#             */
/*   Updated: 2024/12/20 20:47:12 by ibouhlel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	choose_texture(t_data *data, int side)
{
	int	texture_index;

	texture_index = 0;
	if (side == 0 && data->rcast.ray_dir.x > 0)
		texture_index = EAST;
	else if (side == 0 && data->rcast.ray_dir.x < 0)
		texture_index = WEST;
	else if (side == 1 && data->rcast.ray_dir.y > 0)
		texture_index = SOUTH;
	else
		texture_index = NORTH;
	return (texture_index);
}

void	normalize_dir(t_pos *dir)
{
	double	length;

	length = sqrt(dir->x * dir->x + dir->y * dir->y);
	if (length != 0)
	{
		dir->x /= length;
		dir->y /= length;
	}
}

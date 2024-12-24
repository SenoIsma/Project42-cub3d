/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   struct.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ibouhlel <ibouhlel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/21 21:26:03 by ibouhlel          #+#    #+#             */
/*   Updated: 2024/12/24 13:17:34 by ibouhlel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef STRUCT_H
# define STRUCT_H

typedef enum e_direction
{
	NORTH,
	SOUTH,
	EAST,
	WEST
}	t_direction;

typedef struct s_pos
{
	double	x;
	double	y;
}	t_pos;

typedef struct s_pos_bis
{
	int	x;
	int	y;
}	t_pos_texture;

typedef struct s_number
{
	int	nord;
	int	south;
	int	west;
	int	east;
	int	roof;
	int	floor;
}	t_number;

typedef struct s_img
{
	t_number	num;
	char		*nord;
	char		*south;
	char		*west;
	char		*east;
	char		**roof;
	char		**floor;
}	t_img;

typedef struct s_player
{
	t_pos	pos;
	char	direction;
	t_pos	dir;
	t_pos	plane;
}	t_player;

typedef struct s_mlx
{
	void	*textures[4];
	int		*textures_data[4];
	int		texture_width;
	int		texture_height;
	void	*ptr;
	void	*win;
	void	*img;
	char	*addr;
	int		bpp;
	int		line_len;
	int		endian;
	int		color_floor;
	int		color_roof;
}	t_mlx;

typedef struct s_raycasting
{
	double			camera;
	t_pos			ray_dir;
	t_pos_texture	map;
	t_pos			delta_dist;
	t_pos			side_dist;
	t_pos_texture	step;
	int				side;
}	t_raycasting;

typedef struct s_img_info
{
	double	perpwalldist;
	int		lineheight;
	int		start;
	int		end;
	double	wallx;
	int		tex_x;
	int		index;
	double	step;
	double	texpos;
	int		texy;
	int		color;
}	t_img_info;

typedef struct s_data
{
	t_img			img;
	t_player		player;
	t_mlx			mlx;
	t_raycasting	rcast;
	int				keys[65364];
	char			**map;
}	t_data;

#endif
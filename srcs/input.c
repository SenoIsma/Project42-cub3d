/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ibouhlel <ibouhlel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/20 20:34:55 by ibouhlel          #+#    #+#             */
/*   Updated: 2024/12/20 20:39:11 by ibouhlel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	key_press(int keycode, t_data *data)
{
	if (is_valid_keycode(keycode))
		data->keys[keycode] = 1;
	return (0);
}

int	key_release(int keycode, t_data *data)
{
	if (is_valid_keycode(keycode))
		data->keys[keycode] = 0;
	return (0);
}

int	handle_movement(t_data *data)
{
	if (data->keys[XK_Escape])
		close_window(data);
	if (data->keys[XK_w] || data->keys[XK_s])
		move_up_and_down(data);
	if (data->keys[XK_a] || data->keys[XK_d])
		move_right_and_left(data);
	if (data->keys[XK_Left] || data->keys[XK_Right])
		turn_right_and_left(data);
	return (0);
}

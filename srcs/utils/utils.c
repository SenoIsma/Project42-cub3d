/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ibouhlel <ibouhlel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/20 19:59:55 by ibouhlel          #+#    #+#             */
/*   Updated: 2024/12/20 20:37:22 by ibouhlel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

bool	ft_extension(char *file, char *extension)
{
	int	i;
	int	ext_len;

	i = ft_strlen(file) - 1;
	ext_len = ft_strlen(extension) - 1;
	while (ext_len >= 0)
	{
		if (file[i] != extension[ext_len])
		{
			write(2, "Error : Wrong extension.\n", 26);
			return (false);
		}
		i--;
		ext_len--;
	}
	return (true);
}

int	is_valid_keycode(int kc)
{
	return (kc == XK_w || kc == XK_s || kc == XK_Left || \
	kc == XK_Right || kc == XK_a || kc == XK_d || kc == XK_Escape);
}

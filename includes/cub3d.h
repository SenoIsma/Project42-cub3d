/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ibouhlel <ibouhlel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/04 11:43:41 by ibouhlel          #+#    #+#             */
/*   Updated: 2024/12/21 21:32:24 by ibouhlel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <fcntl.h>
# include <string.h>
# include <math.h>
# include <stdbool.h>
# include <X11/keysym.h>
# include "mlx.h"
# include "struct.h"

# define BUFFER_SIZE 42
# define WIDTH 1200
# define HEIGHT 900

/* *************************Dossier Parsing************************* */
bool	map_close(t_data *data);
void	check_map(char **tmp, t_pos_texture begin, t_data *data);
bool	is_player_correct(char **map);
bool	take_map(char **content, t_data *data, int i);
bool	take_map_bis(int i, char **content, t_data *data);
int		go_to_map(char **content, int i);
char	**put_colors(char *content);
bool	put_textures_bis(char *content, t_data *data, int *count);
int		put_textures(char *content, t_data *data, int *count);
bool	count_textures(char **content, t_data *data);
bool	verif_textures_bis(char *s1, char *s2, bool texture);
bool	verif_textures(char **content);
int		take_textures(char **content, t_data *data);
int		count_line(char *file);
int		is_whitespace(char c);
bool	verif_line(char *str);
int		is_map(char c);
bool	is_textures(char *str);
int		ft_atoi(const char *nptr);
int		is_digit(int c);
bool	is_valid_number(const char *str);
bool	verif_fc(char **array);
char	**take_file(char *file);
bool	syntax_map(char **map);
bool	verif_map(t_data *data);
int		parsing(char *file, t_data *data);
/* ***************************************************************** */
/* **********************Dossier GET_NEXT_LINE********************** */
size_t	ft_strlen_c(char *str, char c);
size_t	ft_strlen(const char *s);
char	*ft_strchr(const char *s, int c);
void	*ft_calloc(size_t count, size_t size);
char	*ft_strdup(const char *s);
char	*ft_strjoin(char const *s1, char const *s2);
char	*ft_line(char *str);
char	*ft_read(int fd, char *buffer, char *str);
void	ft_buffer(char *buffer, char *str);
char	*get_next_line(int fd);
/* ***************************************************************** */
/* **************************Dossier utils************************** */
void	ft_printe(char *str);
void	ft_free(void *ptr);
void	clear_tab(char **tab);
void	ft_clean_mlx(t_data *data);
void	ft_clean(t_data *data);
char	*ft_substr(char *s, unsigned int start, size_t len);
int		ft_strncmp(const char *s1, const char *s2, size_t n);
int		ft_strcmp(const char *s1, const char *s2);
void	ft_bzero(void *s, size_t n);
char	**ft_split(char *str, char c);
bool	ft_extension(char *file, char *extension);
int		is_valid_keycode(int kc);
/* ***************************************************************** */
/* ***************************************************************** */
void	my_mlx_pixel_put(t_data *data, int x, int y, int color);
int		ft_init_mlx(t_data *data);
int		is_valid_move(t_data *data, double new_x, double new_y);
void	move_up_and_down(t_data *data);
void	move_right_and_left(t_data *data);
void	turn_right_and_left(t_data *data);
int		key_press(int keycode, t_data *data);
int		key_release(int keycode, t_data *data);
int		handle_movement(t_data *data);
int		close_window(void *param);
void	draw_vertical_line(int x, int start, int end, t_data *data);
void	print_screen(t_data *data, int x, int side);
int		start_game(t_data *data);
int		choose_texture(t_data *data, int side);
void	normalize_dir(t_pos *dir);
void	take_dir(t_data *data);
void	step_info(t_data *data);
int		loop_touch_wall(t_data *data);
void	drawing_time(t_data *data, t_img_info draw, int x);
void	emplacement(t_img_info *draw, t_data *data, int side);
/* ***************************************************************** */
#endif
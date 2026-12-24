/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: donghank <donghank@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/12 23:26:07 by donghank          #+#    #+#             */
/*   Updated: 2026/12/24 13:29:18 by donghank         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include <fcntl.h>
# include <stdlib.h>
# include <unistd.h>
# include "libft.h"

# define TILE_SIZE		32

/* X11 events */
# define EVENT_KEY_PRESS	2
# define EVENT_CLOSE		17
# define KEY_PRESS_MASK		1

# ifdef __linux__
#  include "../mlx_linux/mlx.h"
#  define KEY_W		119
#  define KEY_A		97
#  define KEY_S		115
#  define KEY_D		100
#  define KEY_ESC	65307
# elif __APPLE__
#  include "../mlx_mac/mlx.h"
#  define KEY_W		13
#  define KEY_A		0
#  define KEY_S		1
#  define KEY_D		2
#  define KEY_ESC	53
# endif

/* Characters used in a .ber file */
enum e_tile
{
	FLOOR = '0',
	WALL = '1',
	ITEM = 'C',
	EXIT = 'E',
	PLAYER = 'P'
};

/* rows is NULL-terminated and holds no newline characters */
typedef struct s_map
{
	char	**rows;
	int		width;
	int		height;
	int		item_count;
	int		exit_count;
	int		player_count;
	int		player_x;
	int		player_y;
}	t_map;

typedef struct s_images
{
	void	*floor;
	void	*wall;
	void	*item;
	void	*exit;
	void	*player;
}	t_images;

typedef struct s_game
{
	void		*mlx;
	void		*win;
	t_images	images;
	t_map		map;
	int			move_count;
}	t_game;

/* map_read.c */
char	**read_rows(char *path);
void	free_rows(char **rows);

/* map_check.c */
char	*check_map(t_map *map);

/* map_path.c */
int		is_everything_reachable(t_map *map);

/* render.c */
int		load_images(t_game *game);
void	destroy_images(t_game *game);
void	draw_tile(t_game *game, int x, int y);
void	draw_map(t_game *game);

/* events.c */
int		on_key_press(int key, t_game *game);
int		on_close(t_game *game);

/* main.c */
void	quit(t_game *game, char *error);

#endif

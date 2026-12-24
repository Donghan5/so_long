/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: donghank <donghank@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/12 23:25:44 by donghank          #+#    #+#             */
/*   Updated: 2026/12/24 13:29:38 by donghank         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

/*
	Frees everything and leaves the program. Without an error, the exit status
	is 0.
*/
void	quit(t_game *game, char *error)
{
	if (game->mlx)
		destroy_images(game);
	if (game->win)
		mlx_destroy_window(game->mlx, game->win);
	if (game->mlx)
		mlx_destroy_display(game->mlx);
	free(game->mlx);
	free_rows(game->map.rows);
	if (!error)
		exit(EXIT_SUCCESS);
	ft_putendl_fd("Error", STDERR_FILENO);
	ft_putendl_fd(error, STDERR_FILENO);
	exit(EXIT_FAILURE);
}

static int	is_ber_file(char *path)
{
	size_t	len;

	len = ft_strlen(path);
	return (len > 4 && !ft_strncmp(path + len - 4, ".ber", 5));
}

static void	open_window(t_game *game)
{
	game->mlx = mlx_init();
	if (!game->mlx)
		quit(game, "Cannot start MiniLibX");
	if (!load_images(game))
		quit(game, "Cannot load the images");
	game->win = mlx_new_window(game->mlx, game->map.width * TILE_SIZE,
			game->map.height * TILE_SIZE, "so_long");
	if (!game->win)
		quit(game, "Cannot open a window");
}

int	main(int argc, char **argv)
{
	t_game	game;
	char	*error;

	ft_bzero(&game, sizeof(game));
	if (argc != 2 || !is_ber_file(argv[1]))
		quit(&game, "Usage: ./so_long map.ber");
	game.map.rows = read_rows(argv[1]);
	if (!game.map.rows)
		quit(&game, "Cannot read the map");
	error = check_map(&game.map);
	if (error)
		quit(&game, error);
	open_window(&game);
	draw_map(&game);
	mlx_hook(game.win, EVENT_KEY_PRESS, KEY_PRESS_MASK,
		(void *)on_key_press, &game);
	mlx_hook(game.win, EVENT_CLOSE, 0, (void *)on_close, &game);
	mlx_loop(game.mlx);
	return (0);
}

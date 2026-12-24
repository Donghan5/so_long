/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: donghank <donghank@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 13:29:18 by donghank          #+#    #+#             */
/*   Updated: 2026/12/24 13:29:18 by donghank         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	load_images(t_game *game)
{
	t_images	*images;
	int			width;
	int			height;

	images = &game->images;
	images->floor = mlx_new_image(game->mlx, TILE_SIZE, TILE_SIZE);
	images->wall = mlx_xpm_file_to_image(game->mlx, "imgs/wall.xpm",
			&width, &height);
	images->item = mlx_xpm_file_to_image(game->mlx, "imgs/collectable.xpm",
			&width, &height);
	images->exit = mlx_xpm_file_to_image(game->mlx, "imgs/exit.xpm",
			&width, &height);
	images->player = mlx_xpm_file_to_image(game->mlx, "imgs/play.xpm",
			&width, &height);
	return (images->floor && images->wall && images->item
		&& images->exit && images->player);
}

void	destroy_images(t_game *game)
{
	if (game->images.floor)
		mlx_destroy_image(game->mlx, game->images.floor);
	if (game->images.wall)
		mlx_destroy_image(game->mlx, game->images.wall);
	if (game->images.item)
		mlx_destroy_image(game->mlx, game->images.item);
	if (game->images.exit)
		mlx_destroy_image(game->mlx, game->images.exit);
	if (game->images.player)
		mlx_destroy_image(game->mlx, game->images.player);
}

/*
	The player is not stored in the map: it is drawn over the tile it is on.
*/
void	draw_tile(t_game *game, int x, int y)
{
	void	*image;

	image = game->images.floor;
	if (x == game->map.player_x && y == game->map.player_y)
		image = game->images.player;
	else if (game->map.rows[y][x] == WALL)
		image = game->images.wall;
	else if (game->map.rows[y][x] == ITEM)
		image = game->images.item;
	else if (game->map.rows[y][x] == EXIT)
		image = game->images.exit;
	mlx_put_image_to_window(game->mlx, game->win, image,
		x * TILE_SIZE, y * TILE_SIZE);
}

void	draw_map(t_game *game)
{
	int	x;
	int	y;

	y = 0;
	while (y < game->map.height)
	{
		x = 0;
		while (x < game->map.width)
			draw_tile(game, x++, y);
		y++;
	}
}

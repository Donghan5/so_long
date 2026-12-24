/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: donghank <donghank@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 13:29:18 by donghank          #+#    #+#             */
/*   Updated: 2026/12/24 13:29:18 by donghank         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

/*
	Collects an item, or ends the game on the exit once every item is taken.
*/
static void	enter_tile(t_game *game, char *tile)
{
	if (*tile == ITEM)
	{
		*tile = FLOOR;
		game->map.item_count--;
	}
	else if (*tile == EXIT && game->map.item_count == 0)
	{
		ft_printf("You won in %d moves\n", game->move_count);
		quit(game, NULL);
	}
	else if (*tile == EXIT)
		ft_printf("Items left: %d\n", game->map.item_count);
}

static void	move_player(t_game *game, int dx, int dy)
{
	int	old_x;
	int	old_y;

	old_x = game->map.player_x;
	old_y = game->map.player_y;
	if (game->map.rows[old_y + dy][old_x + dx] == WALL)
		return ;
	game->map.player_x += dx;
	game->map.player_y += dy;
	game->move_count++;
	ft_printf("Moves: %d\n", game->move_count);
	draw_tile(game, old_x, old_y);
	draw_tile(game, game->map.player_x, game->map.player_y);
	enter_tile(game, &game->map.rows[old_y + dy][old_x + dx]);
}

int	on_key_press(int key, t_game *game)
{
	if (key == KEY_W)
		move_player(game, 0, -1);
	else if (key == KEY_S)
		move_player(game, 0, 1);
	else if (key == KEY_A)
		move_player(game, -1, 0);
	else if (key == KEY_D)
		move_player(game, 1, 0);
	else if (key == KEY_ESC)
		quit(game, NULL);
	return (0);
}

int	on_close(t_game *game)
{
	quit(game, NULL);
	return (0);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_path.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: donghank <donghank@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 13:29:18 by donghank          #+#    #+#             */
/*   Updated: 2026/12/24 13:29:18 by donghank         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static char	**copy_rows(t_map *map)
{
	char	**copy;
	int		y;

	copy = ft_calloc(map->height + 1, sizeof(char *));
	y = 0;
	while (copy && y < map->height)
	{
		copy[y] = ft_strdup(map->rows[y]);
		if (!copy[y])
			return (free_rows(copy), NULL);
		y++;
	}
	return (copy);
}

/*
	Turns every tile that can be reached from (x, y) into a wall. The map is
	surrounded by walls, so this never leaves it.
*/
static void	flood_fill(char **rows, int x, int y)
{
	if (rows[y][x] == WALL)
		return ;
	rows[y][x] = WALL;
	flood_fill(rows, x + 1, y);
	flood_fill(rows, x - 1, y);
	flood_fill(rows, x, y + 1);
	flood_fill(rows, x, y - 1);
}

/*
	After filling a copy of the map from the player, any item or exit that is
	left could not be reached.
*/
int	is_everything_reachable(t_map *map)
{
	char	**rows;
	int		reachable;
	int		y;

	rows = copy_rows(map);
	if (!rows)
		return (0);
	flood_fill(rows, map->player_x, map->player_y);
	reachable = 1;
	y = 0;
	while (y < map->height)
	{
		if (ft_strchr(rows[y], ITEM) || ft_strchr(rows[y], EXIT))
			reachable = 0;
		y++;
	}
	free_rows(rows);
	return (reachable);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_check.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: donghank <donghank@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 13:29:18 by donghank          #+#    #+#             */
/*   Updated: 2026/12/24 13:29:18 by donghank         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static int	is_rectangular(t_map *map)
{
	int	y;

	y = 0;
	while (y < map->height)
	{
		if ((int)ft_strlen(map->rows[y]) != map->width)
			return (0);
		y++;
	}
	return (1);
}

static int	is_enclosed(t_map *map)
{
	int	x;
	int	y;

	y = 0;
	while (y < map->height)
	{
		x = 0;
		while (x < map->width)
		{
			if ((y == 0 || y == map->height - 1
					|| x == 0 || x == map->width - 1)
				&& map->rows[y][x] != WALL)
				return (0);
			x++;
		}
		y++;
	}
	return (1);
}

/*
	Counts items, exits and players and remembers where the player starts.
	Returns 0 if the map contains an unknown character.
*/
static int	scan_tiles(t_map *map)
{
	int	x;
	int	y;

	y = -1;
	while (++y < map->height)
	{
		x = -1;
		while (++x < map->width)
		{
			if (!ft_strchr("01CEP", map->rows[y][x]))
				return (0);
			map->item_count += (map->rows[y][x] == ITEM);
			map->exit_count += (map->rows[y][x] == EXIT);
			if (map->rows[y][x] == PLAYER)
			{
				map->player_count++;
				map->player_x = x;
				map->player_y = y;
			}
		}
	}
	return (1);
}

/*
	Measures and checks the map.
	Returns NULL if it can be played, or a message that explains why not.
*/
char	*check_map(t_map *map)
{
	while (map->rows[map->height])
		map->height++;
	if (map->height == 0)
		return ("The map is empty");
	map->width = ft_strlen(map->rows[0]);
	if (!is_rectangular(map))
		return ("The map must be rectangular");
	if (!is_enclosed(map))
		return ("The map must be surrounded by walls");
	if (!scan_tiles(map))
		return ("The map may only contain the characters 0, 1, C, E and P");
	if (map->player_count != 1)
		return ("The map must have exactly one player");
	if (map->exit_count != 1)
		return ("The map must have exactly one exit");
	if (map->item_count < 1)
		return ("The map must have at least one item");
	if (!is_everything_reachable(map))
		return ("The player cannot reach every item and the exit");
	return (NULL);
}

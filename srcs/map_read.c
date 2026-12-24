/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_read.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: donghank <donghank@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 13:29:18 by donghank          #+#    #+#             */
/*   Updated: 2026/12/24 13:29:38 by donghank         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	free_rows(char **rows)
{
	int	i;

	i = 0;
	while (rows && rows[i])
		free(rows[i++]);
	free(rows);
}

static int	count_lines(char *path)
{
	char	*line;
	int		count;
	int		fd;

	fd = open(path, O_RDONLY);
	if (fd == -1)
		return (-1);
	count = 0;
	line = get_next_line(fd);
	while (line)
	{
		count++;
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (count);
}

// returns the next line of fd without its newline
static char	*read_row(int fd)
{
	char	*line;
	char	*row;

	line = get_next_line(fd);
	if (!line)
		return (NULL);
	row = ft_strtrim(line, "\n");
	free(line);
	return (row);
}

/*
	Reads every line of the file. Returns NULL if the file cannot be read.
*/
char	**read_rows(char *path)
{
	char	**rows;
	int		count;
	int		fd;
	int		i;

	count = count_lines(path);
	if (count == -1)
		return (NULL);
	rows = ft_calloc(count + 1, sizeof(char *));
	fd = open(path, O_RDONLY);
	if (!rows || fd == -1)
		return (free(rows), NULL);
	i = 0;
	while (i < count)
		rows[i++] = read_row(fd);
	close(fd);
	return (rows);
}

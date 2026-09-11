/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vbertych <vbertych@student.42prague.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/11 15:46:15 by vbertych          #+#    #+#             */
/*   Updated: 2026/09/11 17:45:00 by vbertych         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*get_next_line(int fd)
{
	static t_file	*files[FD_MAX];
	t_line			line;
	int				res;

	if (fd < 0 || fd >= FD_MAX)
		return (NULL);
	if (files[fd] == NULL)
		files[fd] = new_file(fd);
	if (files[fd] == NULL)
		return (NULL);
	line.size = 0;
	line.cap = 0;
	line.val = NULL;
	res = read_line(&line, files[fd]);
	if (res < 0 || line.size == 0)
	{
		free_file(&files[fd]);
		free(line.val);
		return (NULL);
	}
	return (trim_line(&line));
}

int	read_line(t_line *line, t_file *file)
{
	int	res;
	int	n;

	res = 0;
	while (res == 0)
	{
		if (file->pos == file->len)
		{
			n = read(file->fd, file->buffer, BUFFER_SIZE);
			if (n == 0)
				return (0);
			if (n < 0)
				return (-1);
			file->len = (size_t)n;
			file->pos = 0;
		}
		res = write_line(line, file);
	}
	return (res);
}

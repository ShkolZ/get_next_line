/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vbertych <vbertych@student.42prague.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/11 15:54:32 by vbertych          #+#    #+#             */
/*   Updated: 2026/09/11 17:44:52 by vbertych         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"


int	grow_line(t_line *line, size_t extra)
{
	size_t	new_cap;
	char	*new_val;
	size_t	i;

	if (line->size + extra <= line->cap)
		return (1);
	new_cap = line->cap * 2;
	if (new_cap < line->size + extra)
		new_cap = line->cap + extra;
	new_val = malloc(new_cap + 1);
	if (new_val == NULL)
		return (0);
	i = 0;
	while (i < line->size)
	{
		new_val[i] = line->val[i];
		i++;
	}
	free(line->val);
	line->val = new_val;
	line->cap = new_cap;
	return (1);
}

int	write_line(t_line *line, t_file *file)
{
	size_t	n;
	size_t	i;
	size_t	found;

	n = file->len - file->pos;
	i = 0;
	found = 0;
	while (i < n && file->buffer[file->pos + i] != '\n')
		i++;
	if (i < n)
	{
		n = i + 1;
		found = 1;
	}
	if (!grow_line(line, n))
		return (-1);
	i = 0;
	while (i < n)
	{
		line->val[line->size + i] = file->buffer[file->pos + i];
		i++;
	}
	line->size += n;
	file->pos += n;
	return (found);
}

t_file	*new_file(int fd)
{
	t_file	*file;

	file = malloc(sizeof(t_file));
	if (file == NULL)
		return (NULL);
	file->buffer = malloc(BUFFER_SIZE);
	if (file->buffer == NULL)
	{
		free(file);
		return (NULL);
	}
	file->fd = fd;
	file->pos = 0;
	file->len = 0;
	return (file);
}

void	free_file(t_file **file)
{
	if (file == NULL || *file == NULL )
		return ;
	if ((*file)->buffer != NULL)
		free((*file)->buffer);
	free(*file);
	*file = NULL;
}

char	*trim_line(t_line *line)
{
	char	*trimmed;
	size_t	i;

	trimmed = malloc(line->size + 1);
	if (!trimmed)
		return (NULL);
	i = 0;
	while (i < line->size)
	{
		trimmed[i] = line->val[i];
		i++;
	}
	trimmed[i] = '\0';
	free(line->val);
	return (trimmed);
}

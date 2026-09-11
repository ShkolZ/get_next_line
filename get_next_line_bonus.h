/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vbertych <vbertych@student.42prague.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/03 14:36:16 by vbertych          #+#    #+#             */
/*   Updated: 2026/09/11 18:04:36 by vbertych         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# include <stdlib.h>
# include <unistd.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# define FD_MAX 1024

typedef struct s_line
{
	char	*val;
	size_t	size;
	size_t	cap;
}	t_line;

typedef struct s_file
{
	int		fd;
	char	*buffer;
	size_t	pos;
	size_t	len;
}	t_file;

char	*get_next_line(int fd);
int		write_line(t_line *line, t_file *file);
int		read_line(t_line *line, t_file *file);
int		grow_line(t_line *line, size_t extra);
char	*trim_line(t_line *line);
t_file	*new_file(int fd);
void	free_file(t_file **slot);

#endif

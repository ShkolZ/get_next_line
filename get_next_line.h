/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vbertych <vbertych@student.42prague.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/03 14:36:16 by vbertych          #+#    #+#             */
/*   Updated: 2026/09/11 14:02:13 by vbertych         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <stdlib.h>
# include <unistd.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

/*
** FD_MAX: how many file descriptors we can remember at the same time.
** Anything outside 0..FD_MAX-1 is refused, otherwise files[fd] below
** would read or write memory outside of the array.
*/
# define FD_MAX 1024

/*
** t_line - the line we are building up for the caller.
**
** val  : the buffer we will hand back (always has room for a final '\0').
** size : how many bytes of real text are stored in val right now.
** cap  : how many bytes val can hold, not counting the '\0'.
**
** size and cap are separate on purpose.  We let cap grow faster than size
** (we double it) so that a long line does not need a fresh malloc + copy
** for every single chunk we append.
*/
typedef struct s_line
{
	char	*val;
	size_t	size;
	size_t	cap;
}	t_line;

/*
** t_file - what we have to remember about one fd between two calls.
**
** fd     : the descriptor this state belongs to.
** buffer : the BUFFER_SIZE bytes that read() fills.
** pos    : index of the first byte we have NOT given to the caller yet.
** len    : how many bytes read() actually put in buffer last time.
**
** len is the field the old version was missing.  read() is allowed to
** return fewer bytes than we asked for (always on the last chunk of a
** file, and at any time on a pipe or a terminal), so the valid data is
** buffer[pos .. len-1] - NOT buffer[pos .. BUFFER_SIZE-1].  Without len
** we were reading bytes read() never wrote.
**
** "buffer is empty" is simply pos == len.
*/
typedef struct s_file
{
	int		fd;
	char	*buffer;
	size_t	pos;
	size_t	len;
}	t_file;

char	*get_next_line(int fd);
int		write_line(t_line *line, t_file *file);
int		grow_line(t_line *line, size_t extra);
char	*trim_line(t_line *line);
t_file	*new_file(int fd);
void	free_file(t_file **slot);

#endif

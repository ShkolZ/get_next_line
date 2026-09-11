_This project has been created as part of the 42 curriculum by vbertych_

## Description

This project recreates the function which gives you a possibility to read from a file which file descriptor you have line by line

## Instructions

To compile with some program you can use:

```
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 -c get_next_line.c get_next_line_utils.c (some main.c)
cc get_next_line.o get_next_line_utils.o main.o -o gnl;

```

or you can create a lib

## Resources

Used google to find what static variable means and how -D flag works

#include "main.h"
#include <fcntl.h>
#include <stdlib.h>
#include <stdio.h>

/**
 * close_file - Closes a file and checks for errors.
 * @fd: File descriptor to close.
 */
void close_file(int fd)
{
	if (close(fd) == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't close fd %d\n", fd);
	exit(100);
	}
}

/**
 * copy_file - Copies data from one file to another.
 * @fd_from: Source file descriptor.
 * @fd_to: Destination file descriptor.
 * @argv: Command-line arguments.
 */
void copy_file(int fd_from, int fd_to, char *argv[])
{
	char buffer[1024];
	ssize_t bytes_read;
	ssize_t bytes_written;

	bytes_read = read(fd_from, buffer, 1024);
	while (bytes_read > 0)
	{
		bytes_written = write(fd_to, buffer, bytes_read);
		if (bytes_written != bytes_read)
		{
			dprintf(STDERR_FILENO,
				"Error: Can't write to %s\n", argv[2]);
			close(fd_from);
			close(fd_to);
			exit(99);
		}
		bytes_read = read(fd_from, buffer, 1024);
	}
	if (bytes_read == -1)
	{
		dprintf(STDERR_FILENO,
			"Error: Can't read from file %s\n", argv[1]);
		close(fd_from);
		close(fd_to);
		exit(98);
	}
}

/**
 * main - Copies the contents of one file to another.
 * @argc: Number of command-line arguments.
 * @argv: Array of command-line arguments.
 *
 * Return: 0 on success.
 */
int main(int argc, char *argv[])
{
	int fd_from;
	int fd_to;

	if (argc != 3)
	{
		dprintf(STDERR_FILENO, "Usage: cp file_from file_to\n");
		exit(97);
	}
	fd_from = open(argv[1], O_RDONLY);
	if (fd_from == -1)
	{
		dprintf(STDERR_FILENO,
			"Error: Can't read from file %s\n", argv[1]);
		exit(98);
	}
	fd_to = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0664);
	if (fd_to == -1)
	{
		dprintf(STDERR_FILENO,
			"Error: Can't write to %s\n", argv[2]);
		close(fd_from);
		exit(99);
	}
	copy_file(fd_from, fd_to, argv);
	close_file(fd_from);
	close_file(fd_to);
	return (0);
}

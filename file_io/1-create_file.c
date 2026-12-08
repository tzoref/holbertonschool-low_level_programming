#include "main.h"
#include <fcntl.h>

/**
 * create_file - Creates a file and writes text to it.
 * @filename: Name of the file.
 * @text_content: Text to write to the file.
 *
 * Return: 1 on success, -1 on failure.
 */
int create_file(const char *filename, char *text_content)
{
	int fd;
	size_t len;
	ssize_t bytes_written;

	len = 0;
	if (filename == NULL)
		return (-1);
	fd = open(filename, O_CREAT | O_WRONLY | O_TRUNC, 0600);
	if (fd == -1)
		return (-1);
	if (text_content == NULL)
	{
		close(fd);
		return (1);
	}
	while (text_content[len] != '\0')
		len++;
	bytes_written = write(fd, text_content, len);
	close(fd);
	if (bytes_written == -1 || (size_t)bytes_written != len)
		return (-1);
	return (1);
}

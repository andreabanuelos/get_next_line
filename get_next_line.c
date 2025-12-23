/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abanuelo <abanuelo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/22 21:55:18 by abanuelo          #+#    #+#             */
/*   Updated: 2025/10/30 19:15:19 by abanuelo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*ft_free(char *buffer, char *storage)
{
	char	*aux;

	aux = ft_strjoin(buffer, storage);
	free(buffer);
	return (aux);
}

char	*ft_read_fd(int fd, char *buffer)
{
	char	*storage;
	int		i;

	if (!buffer)
		buffer = ft_calloc(1, 1);
	storage = ft_calloc(BUFFER_SIZE + 1, sizeof(char));
	if (!storage)
		return (NULL);
	i = 1;
	while (!ft_strchr(storage, '\n') && i > 0)
	{
		i = read(fd, storage, BUFFER_SIZE);
		if (i == -1)
		{
			free(storage);
			free(buffer);
			return (NULL);
		}
		storage[i] = '\0';
		buffer = ft_free(buffer, storage);
		if (!buffer)
			return (NULL);
	}
	free(storage);
	return (buffer);
}

char	*get_next_line(int fd)
{
	static char	*buffer;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	buffer = ft_read_fd(fd, buffer);
	if (!buffer)
		return (NULL);
	line = ft_line(buffer);
	buffer = ft_rest(buffer);
	if (!line || line[0] == '\0')
	{
		free(line);
		return (NULL);
	}
	return (line);
}

char	*ft_line(char *buffer)
{
	size_t	i;
	char	*line;

	i = 0;
	if (!buffer)
		return (NULL);
	while (buffer[i] && buffer[i] != '\n')
		i++;
	line = ft_calloc(i + 2, sizeof(char));
	i = 0;
	while (buffer[i] && buffer[i] != '\n')
	{
		line[i] = buffer[i];
		i++;
	}
	if (buffer[i] && buffer[i] == '\n')
		line[i++] = '\n';
	return (line);
}

char	*ft_rest(char *buffer)
{
	size_t	i;
	size_t	j;
	char	*rest;

	if (!buffer)
		return (NULL);
	i = 0;
	while (buffer[i] && buffer[i] != '\n')
		i++;
	if (!buffer[i] || buffer[i + 1] == '\0')
	{
		free (buffer);
		return (NULL);
	}
	rest = ft_calloc(ft_strlen(buffer + i + 1) + 1, sizeof(char));
	if (!rest)
		return (NULL);
	i++;
	j = 0;
	while (buffer[i])
		rest[j++] = buffer[i++];
	free(buffer);
	return (rest);
}

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("prueba.txt", O_RDONLY);
	if (fd < 0)
	{
		perror("Error al abrir el archivo");
		return (1);
	}
	line = get_next_line(fd);
 	while (line)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	free(line);
	close(fd);
	return (0);
}

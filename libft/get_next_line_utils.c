/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sizgi <sizgi@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/11 15:06:07 by sizgi             #+#    #+#             */
/*   Updated: 2025/03/06 15:19:34 by sizgi            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	new_line_check(char *small_buffer)
{
	int	i;

	i = 0;
	while (small_buffer && small_buffer[i] != '\0')
	{
		if (small_buffer[i] == '\n')
			return (i);
		i++;
	}
	return (-1);
}

char	*get_next_line_strjoin(char const *s1, char const *s2, int index,
		int size)
{
	int		i;
	char	*m;

	if (s1 == NULL && s2 == NULL)
		return (NULL);
	i = ft_strlen(s1);
	m = ft_calloc((i + size + 1), sizeof(char));
	if (!m)
		return (NULL);
	i = 0;
	while (s1 != NULL && s1[i] != '\0')
	{
		m[i] = s1[i];
		i++;
	}
	while (s2 != NULL && s2[index] != '\0' && index < size)
		m[i++] = s2[index++];
	m[i] = '\0';
	return (m);
}

char	*fail_check(char *s1, char **s2)
{
	if (s1)
		free(s1);
	if (*s2)
		free(*s2);
	*s2 = NULL;
	return (NULL);
}

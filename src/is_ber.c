/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   is_ber.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crios <crios@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/20 12:41:14 by crios             #+#    #+#             */
/*   Updated: 2024/09/20 14:14:51 by crios            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

int	is_ber_file(const char *filename)
{
	const char	*extension;
	size_t		len;
	size_t		ext_len;

	extension = ".ber";
	len = ft_strlen(filename);
	ext_len = ft_strlen(extension);
	if (len < ext_len)
		return (0);
	return (ft_strncmp(filename + len - ext_len, extension, ext_len) == 0);
}

int	open_ber_file(const char *filename)
{
	int	file;

	if (!is_ber_file(filename))
	{
		ft_printf("Error:\nThe file must have a .ber extension.\n");
		return (-1);
	}
	file = open(filename, O_RDONLY);
	if (file < 0)
	{
		ft_printf("Error:\nError opening file\n");
		return (-1);
	}
	return (file);
}

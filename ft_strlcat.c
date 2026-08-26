/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: azdursun <azdursun@student.42istanbul.com. +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/04 11:29:05 by azdursun          #+#    #+#             */
/*   Updated: 2026/08/27 00:34:49 by azdursun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlcat(char *dst, const char *src, size_t size)
{
	size_t	dst_len;
	size_t	src_len;
	size_t	d_count;
	size_t	s_count;

	src_len = ft_strlen(src);
	dst_len = 0;
	while (dst_len < size && dst[dst_len])
		dst_len++;
	if (dst_len == size)
		return (size + src_len);
	d_count = dst_len;
	s_count = 0;
	while (src[s_count] && (d_count + 1) < size)
	{
		dst[d_count] = src[s_count];
		d_count++;
		s_count++;
	}
	dst[d_count] = '\0';
	return (dst_len + src_len);
}

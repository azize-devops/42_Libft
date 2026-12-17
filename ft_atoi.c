/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: azdursun <azdursun@student.42istanbul.com. +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/11 23:14:54 by azdursun          #+#    #+#             */
/*   Updated: 2026/08/27 05:49:20 by azdursun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	ft_isspace(int c)
{
	return ((c >= 9 && c <= 13) || (32 == c));
}

int	ft_atoi(const char *nptr)
{
	int		s_str;
	long	r_str;

	s_str = 1;
	r_str = 0;
	while (ft_isspace(*nptr))
		nptr++;
	if (*nptr == '+' || *nptr == '-')
	{
		if (*nptr == '-')
			s_str = -1;
		nptr++;
	}
	while (ft_isdigit(*nptr))
	{
		r_str = (r_str * 10) + (*nptr - '0');
		nptr++;
	}
	return ((int)(r_str * s_str));
}

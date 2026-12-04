/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_fd_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zesarayc <zesarayc@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/11 20:20:00 by zesarayc          #+#    #+#             */
/*   Updated: 2026/09/11 20:23:00 by zesarayc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	ft_putstr_fd(int fd, const char *s)
{
	if (!s)
		return ;
	write(fd, s, ft_strlen(s));
}

void	ft_putnbr_fd(int fd, int n)
{
	char	c;

	if (n < 0)
	{
		write(fd, "-", 1);
		n = -n;
	}
	if (n >= 10)
		ft_putnbr_fd(fd, n / 10);
	c = (n % 10) + '0';
	write(fd, &c, 1);
}

void	ft_putdouble2_fd(int fd, double d)
{
	int	integer;
	int	frac;

	if (d < 0)
	{
		write(fd, "-", 1);
		d = -d;
	}
	integer = (int)d;
	frac = (int)((d - integer) * 100.0 + 0.5);
	if (frac >= 100)
	{
		integer++;
		frac = 0;
	}
	ft_putnbr_fd(fd, integer);
	write(fd, ".", 1);
	if (frac < 10)
		write(fd, "0", 1);
	ft_putnbr_fd(fd, frac);
}

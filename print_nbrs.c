/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_nbrs.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haait-ba <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 15:30:00 by haait-ba          #+#    #+#             */
/*   Updated: 2026/12/02 19:00:00 by haait-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putnbr(long n)
{
	char	tab[20];
	int		i;
	int		count;

	count = 0;
	if (n < 0)
	{
		n = -n;
		if (write(1, "-", 1) == -1)
			return (-1);
		count++;
	}
	i = 0;
	if (n == 0)
		tab[i++] = '0';
	while (n > 0)
	{
		tab[i++] = n % 10 + '0';
		n = n / 10;
	}
	count += i;
	while (i > 0)
	{
		if (write(1, &tab[--i], 1) == -1)
			return (-1);
	}
	return (count);
}

int	ft_putnbr_base(unsigned long n, char *base)
{
	char			tab[64];
	int				i;
	int				count;
	unsigned long	len;

	len = ft_strlen(base);
	i = 0;
	if (n == 0)
		tab[i++] = base[0];
	while (n > 0)
	{
		tab[i++] = base[n % len];
		n = n / len;
	}
	count = i;
	while (i > 0)
	{
		if (write(1, &tab[--i], 1) == -1)
			return (-1);
	}
	return (count);
}

int	ft_putptr(void *p)
{
	int	count;

	if (p == NULL)
		return (write(1, "(nil)", 5));
	if (write(1, "0x", 2) == -1)
		return (-1);
	count = ft_putnbr_base((unsigned long)p, "0123456789abcdef");
	if (count == -1)
		return (-1);
	return (2 + count);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haait-ba <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 15:30:00 by haait-ba          #+#    #+#             */
/*   Updated: 2026/12/02 19:00:00 by haait-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_format(char c, va_list *ap)
{
	if (c == 'c')
		return (ft_print_char(va_arg(*ap, int)));
	if (c == 's')
		return (ft_print_str(va_arg(*ap, char *)));
	if (c == 'd' || c == 'i')
		return (ft_putnbr(va_arg(*ap, int)));
	if (c == 'u')
		return (ft_putnbr_base(va_arg(*ap, unsigned int), "0123456789"));
	if (c == 'x')
		return (ft_putnbr_base(va_arg(*ap, unsigned int), "0123456789abcdef"));
	if (c == 'X')
		return (ft_putnbr_base(va_arg(*ap, unsigned int), "0123456789ABCDEF"));
	if (c == 'p')
		return (ft_putptr(va_arg(*ap, void *)));
	if (c == '%')
		return (ft_print_char('%'));
	return (0);
}

int	ft_add(int count, int ret)
{
	if (count == -1 || ret == -1)
		return (-1);
	return (count + ret);
}

int	ft_printf(const char *format, ...)
{
	va_list	ap;
	int		i;
	int		count;

	if (!format)
		return (-1);
	va_start(ap, format);
	i = 0;
	count = 0;
	while (format[i] && count != -1)
	{
		if (format[i] == '%' && format[i + 1])
		{
			i++;
			count = ft_add(count, ft_format(format[i], &ap));
		}
		else if (format[i] != '%')
			count = ft_add(count, ft_print_char(format[i]));
		i++;
	}
	va_end(ap);
	return (count);
}

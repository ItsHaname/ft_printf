/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haait-ba <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 15:30:00 by haait-ba          #+#    #+#             */
/*   Updated: 2026/12/02 18:00:00 by haait-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <unistd.h>
# include "libft/libft.h"

/* ft_printf.c */
int	ft_printf(const char *format, ...);
int	ft_format(char c, va_list *args);
int	ft_add(int count, int ret);

/* print_chars.c */
int	ft_print_char(int c);
int	ft_print_str(char *s);

/* print_nbrs.c */
int	ft_putnbr(long n);
int	ft_putnbr_base(unsigned long n, char *base);
int	ft_putptr(void *p);

#endif

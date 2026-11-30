#include "ft_printf.h"

int		ft_print_char(int c)
{
	ft_putchar_fd(c, 1);
    return (1);
}

int		ft_print_str(char *s)
{
	if(s == NULL)
		ft_pustr_fd("null",1);
	ft_putstr(s,1);
	return((int)ft_strlen(s));
}

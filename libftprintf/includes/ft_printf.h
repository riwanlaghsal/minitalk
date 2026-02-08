/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rlaghsal <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/23 15:22:05 by rlaghsal          #+#    #+#             */
/*   Updated: 2026/02/06 12:34:22 by rlaghsal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>
# include <string.h>
# include <sys/types.h>
# include <sys/stat.h>
# include <fcntl.h>
# include <stdint.h>
# include <stdarg.h>

size_t	ft_putstr(char *s);
void	ft_print_hexa(char format, unsigned int n, size_t *i);
size_t	ft_print_ui(unsigned int nb);
size_t	ft_putnbr(int n);
size_t	ft_putchar(char c);
size_t	ft_print_ptr(void *ptr);
int		ft_printf(const char *format, ...);

#endif

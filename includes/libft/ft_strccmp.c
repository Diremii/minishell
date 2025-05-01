/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strccmp.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: humontas <humontas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/17 13:32:38 by humontas          #+#    #+#             */
/*   Updated: 2025/04/30 18:14:31 by humontas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_strccmp(const char *s1, const char *s2, const char c)
{
	int	i;

	if (!s1)
		return (-*s2);
	else if (!s2)
		return (*s1);
	i = 0;
	while (s1[i] && s2[i] && s1[i] == s2[i] && s1[i] != c && s2[i] != c)
		i++;
	if (s1[i] == c)
		return (-s2[i]);
	else if (s2[i] == c)
		return (s1[i]);
	else
		return (s1[i] - s2[i]);
}

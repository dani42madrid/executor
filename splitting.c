/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   splitting.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danielm3 <danielm3@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/05 11:44:37 by danielm3          #+#    #+#             */
/*   Updated: 2025/05/15 20:07:40 by danielm3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

/* Appends a new token to an existing NULL-terminated string array. */
/* Allocates a larger array, duplicates entries, adds the new string, */
/* and frees the old array. */
static char	**ft_split_append(char **array, char *str)
{
	char	**new_array;
	int		len;
	int		i;

	len = 0;
	while (array && array[len])
		len++;
	new_array = (char **)malloc(sizeof(char *) * (len + 2));
	if (!new_array)
		return (NULL);
	i = 0;
	while (array && array[i])
	{
		new_array[i] = ft_strdup(array[i]);
		i++;
	}
	new_array[i] = ft_strdup(str);
	new_array[i + 1] = NULL;
	free_str_array(array);
	return (new_array);
}

/* Updates single- and double-quote state based on the current character. */
/* Toggles quote flags to prevent splitting inside matching quote contexts. */
static void	ft_update_quotes(char c, int *squote, int *dquote)
{
	if (c == '\'' && *dquote == 0)
		*squote = !(*squote);
	else if (c == '\"' && *squote == 0)
		*dquote = !(*dquote);
}

/* Extracts a substring from cmd between start and end, trims quotes, */
/* and appends it. Uses ft_split_append to add the cleaned token to the */
/* args array. */
static char	**ft_append_token(char **args, char *cmd, int start, int end)
{
	char	*token;
	char	*clean;

	token = ft_substr(cmd, start, end - start);
	if (!token)
		return (args);
	clean = ft_strtrim(token, "'\"");
	free(token);
	if (!clean)
		return (args);
	args = ft_split_append(args, clean);
	free(clean);
	return (args);
}

/* Iterates over the command string, splitting on unquoted spaces into */
/* tokens. Manages quote context and calls ft_append_token for each  */
/* identified token. */
static char	**ft_split_loop(char *cmd, int *squote, int *dquote)
{
	int		i;
	int		start;
	char	**args;

	i = 0;
	start = 0;
	args = NULL;
	while (cmd[i])
	{
		ft_update_quotes(cmd[i], squote, dquote);
		if (cmd[i] == ' ' && *squote == 0 && *dquote == 0)
		{
			if (i > start)
				args = ft_append_token(args, cmd, start, i);
			while (cmd[i] == ' ')
				i++;
			start = i;
			continue ;
		}
		i++;
	}
	if (i > start)
		args = ft_append_token(args, cmd, start, i);
	return (args);
}

/* Splits a command string into tokens, taking into account single and  */
/* double quotes to group spaces. Returns a NULL-terminated array of argument */
/* strings suitable for execve. */

char	**split_command(char *cmd)
{
	int		squote;
	int		dquote;
	char	**args;

	squote = 0;
	dquote = 0;
	args = NULL;
	args = ft_split_loop(cmd, &squote, &dquote);
	return (args);
}

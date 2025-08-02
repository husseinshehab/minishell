/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd1.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ldarsa <ldarsa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/16 10:51:43 by ldarsa            #+#    #+#             */
/*   Updated: 2024/12/07 18:02:31 by ldarsa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

void	create_hidden_pwd(t_minishell *mini)
{
	char	*dir;
	char	*pwd;

	dir = get_env_path("PWD=", mini, 4);
	pwd = ft_strjoin("PWD=", dir);
	free(dir);
	mini->env = pushtoback_env(mini->env, pwd, 0);
	free(pwd);
}

void	create_hidden_oldpwd(t_minishell *mini)
{
	char	*dir;
	char	*pwd;

	dir = get_env_path("OLDPWD=", mini, 7);
	pwd = ft_strjoin("OLDPWD=", dir);
	free(dir);
	mini->env = pushtoback_env(mini->env, pwd, 0);
	free(pwd);
}

char	*get_env_path(const char *location, t_minishell *mini, int size)
{
	t_env	*ptr;

	ptr = mini->env;
	while (ptr)
	{
		if (strncmp(location, ptr->string, size) == 0)
			return (ft_substr(ptr->string, size, strlen(ptr->string) - size));
		ptr = ptr->next;
	}
	return (NULL);
}

int	update_old_pwd(t_minishell *mini, const char *dir)
{
	t_env	*ptr;
	int		flag;

	flag = 0;
	ptr = mini->env;
	while (ptr)
	{
		if (strncmp("OLDPWD=", ptr->string, 7) == 0)
		{
			free(ptr->string);
			ptr->string = ft_strjoin("OLDPWD=", dir);
			flag = 1;
		}
		ptr = ptr->next;
	}
	return (flag);
}

int	go_to_home(t_minishell *mini)
{
	char	*home_path;
	char	currentpwd[BUFFER_SIZE];

	if (!update_old_pwd(mini, currentpwd))
		return (0);
	home_path = get_env_path("HOME=", mini, 5);
	if (home_path == NULL)
	{
		printf("cd: HOME not set!\n");
		return (0);
	}
	if (chdir(home_path) == -1)
	{
		perror("cd");
		free(home_path);
		return (0);
	}
	if (!getcwd(currentpwd, BUFFER_SIZE))
		return (0);
	update_pwd(mini, currentpwd);
	free(home_path);
	return (1);
}

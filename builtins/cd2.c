/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd2.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ldarsa <ldarsa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/24 16:36:11 by ldarsa            #+#    #+#             */
/*   Updated: 2024/12/10 15:32:26 by ldarsa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./../includes/minishell.h"

int	go_back(t_minishell *mini)
{
	char	currentpwd[BUFFER_SIZE];
	char	*prev_pwd;
	char	*pwd;
	char	*temp;

	prev_pwd = get_env_path("PWD=", mini, 4);
	if (chdir("..") == -1)
	{
		perror("chdir");
		free(prev_pwd);
	}
	update_old_pwd(mini, prev_pwd);
	if (getcwd(currentpwd, sizeof(currentpwd)) == NULL)
	{
		free(prev_pwd);
		temp = get_env_path("PWD=", mini, 4);
		pwd = ft_strjoin(temp, "/..");
		free(temp);
		update_pwd(mini, pwd);
		free(pwd);
		return (0);
	}
	if (update_pwd(mini, currentpwd))
		return (free(prev_pwd), 0);
	return (free(prev_pwd), 1);
}

int	update_pwd(t_minishell *mini, const char *dir)
{
	t_env	*ptr;
	int		flag;

	flag = 0;
	ptr = mini->env;
	while (ptr)
	{
		if (strncmp("PWD=", ptr->string, 4) == 0)
		{
			free(ptr->string);
			ptr->string = ft_strjoin("PWD=", dir);
			flag = 1;
		}
		ptr = ptr->next;
	}
	return (flag);
}

int	go_to_slash(t_minishell *mini)
{
	char	currentpwd[BUFFER_SIZE];
	char	*prev_pwd;

	prev_pwd = get_env_path("PWD=", mini, 4);
	if (chdir("/") == -1)
	{
		perror("chdir");
		free(prev_pwd);
	}
	update_old_pwd(mini, prev_pwd);
	if (getcwd(currentpwd, sizeof(currentpwd)) == NULL)
	{
		free(prev_pwd);
		update_pwd(mini, currentpwd);
		return (1);
	}
	if (update_pwd(mini, currentpwd))
		return (free(prev_pwd), 0);
	return (free(prev_pwd), 1);
}

int	go_to_last(t_minishell *mini)
{
	char	*last_path;
	char	currentpwd[BUFFER_SIZE];

	getcwd(currentpwd, BUFFER_SIZE);
	last_path = get_env_path("OLDPWD=", mini, 7);
	if (chdir(last_path) == -1)
		return (perror("cd"), free(last_path), 1);
	update_old_pwd(mini, currentpwd);
	if (update_pwd(mini, last_path))
	{
		free(last_path);
		return (0);
	}
	return (1);
}

int	ft_cd_helper(struct stat statbuf, char *cwd, t_minishell *mini, char **path)
{
	if (S_ISDIR(statbuf.st_mode))
	{
		getcwd(cwd, BUFFER_SIZE);
		if (update_old_pwd(mini, cwd))
		{
			if (chdir(path[1]) == -1)
			{
				return (perror("cd"), 1);
			}
			getcwd(cwd, BUFFER_SIZE);
			update_pwd(mini, cwd);
		}
	}
	return (0);
}

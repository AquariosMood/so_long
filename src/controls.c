/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   controls.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: crios <crios@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/31 16:47:37 by crios             #+#    #+#             */
/*   Updated: 2024/09/20 14:58:05 by crios            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

void	calculate_new_position(t_CalculateNewPositionParams params)
{
	*params.new_x = params.game->player_x;
	*params.new_y = params.game->player_y;
	*params.new_player_img = params.game->player_img;
	if (params.keycode == KEY_LEFT)
	{
		*params.new_x -= 1;
		*params.new_player_img = params.game->player_img_left;
	}
	else if (params.keycode == KEY_RIGHT)
	{
		*params.new_x += 1;
		*params.new_player_img = params.game->player_img_right;
	}
	else if (params.keycode == KEY_UP)
	{
		*params.new_y -= 1;
		*params.new_player_img = params.game->player_img_up;
	}
	else if (params.keycode == KEY_DOWN)
	{
		*params.new_y += 1;
		*params.new_player_img = params.game->player_img_down;
	}
}

int	handle_movement(int keycode, t_game *game)
{
	t_CalculateNewPositionParams	params;
	int								new_x;
	int								new_y;
	void							*new_player_img;

	params.keycode = keycode;
	params.game = game;
	params.new_x = &new_x;
	params.new_y = &new_y;
	params.new_player_img = &new_player_img;
	calculate_new_position(params);
	if (can_move(game, new_x, new_y))
	{
		if (new_x != game->player_x || new_y != game->player_y)
		{
			update_player_position(game, new_x, new_y, new_player_img);
			game->total_moves++;
			ft_printf("%s", "Nombre total de déplacements :");
			ft_printf("%d\n", game->total_moves);
		}
	}
	return (0);
}

void	handle_special_keys(int keycode, t_game *game)
{
	if (keycode == 65307)
	{
		ft_printf("%s", "Touche Échap pressée - fermeture du programme\n");
		free_game_resources(game);
		exit(0);
	}
}

int	handle_key(int keycode, t_game *game)
{
	handle_special_keys(keycode, game);
	handle_movement(keycode, game);
	return (0);
}

int	update_game(t_game *game)
{
	if (!game || !game->player_img || !game->keys)
	{
		ft_printf("%s", "Error: game, player_img, or keys is NULL\n");
		return (-1);
	}
	if (game->keys[KEY_LEFT] || game->keys[KEY_RIGHT] || game->keys[KEY_UP]
		|| game->keys[KEY_DOWN])
	{
		if (game->keys[KEY_LEFT])
			handle_key(KEY_LEFT, game);
		if (game->keys[KEY_UP])
			handle_key(KEY_UP, game);
		if (game->keys[KEY_RIGHT])
			handle_key(KEY_RIGHT, game);
		if (game->keys[KEY_DOWN])
			handle_key(KEY_DOWN, game);
	}
	return (0);
}

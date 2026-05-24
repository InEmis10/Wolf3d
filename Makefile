##
## EPITECH PROJECT, 2026
## BS_Wolf3d
## File description:
## Makefile
##

CC = clang
CFLAGS = -Wall -Wextra -Iinclude -g3
CSFML_FLAGS = -lcsfml-window -lcsfml-system -lcsfml-graphics -lcsfml-audio
LDFLAGS = -lm
NAME = wolf3d

COMMON_SRC = src/ai/enemy_ai.c \
	src/ai/enemy_anim_sync.c \
	src/ai/enemy_anim.c \
	src/ai/enemy_move.c \
	src/ai/enemy_nav.c \
	src/ai/enemy_shoot_frames.c \
	src/ai/enemy_walk_frames.c

COMMON_SRC += src/Astar/astar_ctx.c \
	src/Astar/astar_heap.c \
	src/Astar/astar_path.c \
	src/Astar/astar.c


COMMON_SRC += src/free/free_game.c \
	src/free/free_map.c \
	src/free/free_player.c \
	src/free/free_gui_texture.c

COMMON_SRC += src/game_loop/check/is_wall.c

COMMON_SRC += src/controls/controller_moves.c
COMMON_SRC += src/controls/mouse_moves.c

COMMON_SRC += src/save/restore_settings.c \
	src/save/save_settings.c \
	src/save/restore_player.c \
	src/save/save_player.c

COMMON_SRC += src/game_loop/mini_map/mini_map_circle.c \
	src/game_loop/mini_map/mini_map_cone.c \
	src/game_loop/mini_map/mini_map_rect.c \
	src/game_loop/mini_map/mini_map_render.c \
	src/game_loop/mini_map/mini_map_utils.c

COMMON_SRC += src/game_loop/render/sprites/is_valid.c \
	src/game_loop/render/sprites/sort_sprites.c \
	src/game_loop/render/sprites/sprite_compute.c \
	src/game_loop/render/sprites/sprite_draw.c \
	src/game_loop/render/sprites/sprite_manager.c

COMMON_SRC += src/game_loop/render/weapons/init_weapons.c \
	src/game_loop/render/weapons/weapons.c

COMMON_SRC += src/game_loop/render/apply_shading.c \
	src/game_loop/render/draw_floor_and_ceiling.c \
	src/game_loop/render/proces_column.c \
	src/game_loop/render/raycasting.c \
	src/game_loop/render/render_utils.c \
	src/game_loop/render/render.c \
	src/game_loop/render/wall_textures.c

COMMON_SRC += src/game_loop/update/smooth_cam.c \
	src/game_loop/update/update_cam.c \
	src/game_loop/update/animate_shoot.c \
	src/game_loop/update/update_moves.c \
	src/game_loop/update/update.c

COMMON_SRC += src/game_loop/change_res.c \
	src/game_loop/display_ammo.c \
	src/game_loop/display_live_score.c \
	src/game_loop/display_scoreboard.c \
	src/game_loop/display.c \
	src/game_loop/events.c \
	src/game_loop/game_loop.c

##EVENT
COMMON_SRC += src/game_loop/event/pause_game.c \
	src/game_loop/event/light_on.c \
	src/game_loop/event/close_window.c \
	src/game_loop/event/earthquake.c \
	src/game_loop/event/reload.c

COMMON_SRC += src/init/init_game.c \
	src/init/init_map.c \
	src/init/init_settings.c \
	src/init/init_sprites.c \
	src/init/init_player.c \
	src/init/init_player_position.c \
	src/init/init_stats.c \

COMMON_SRC += src/music/play_music.c

COMMON_SRC += src/wolf3d.c

##GUI / WIDGETS
COMMON_SRC += src/gui/draw_gui.c \
	src/gui/pause/set_up.c \
	src/gui/widgets/create_frame.c \
	src/gui/widgets/button_handler.c \
	src/gui/widgets/button/button_update.c \
	src/gui/widgets/text_utils.c \
	src/gui/init_font.c \
	src/gui/widgets/transfrom_from_parent.c \
	src/gui/widgets/frame_update.c \
	src/gui/widgets/get_widgets_absolute.c \
	src/gui/asset_loader.c \
	src/gui/widgets/scale_texture.c \
	src/gui/mainmenu/set_fullscreen.c

##MAIN MENU
COMMON_SRC += src/gui/mainmenu/set_up.c \
	src/gui/mainmenu/play_button.c \
	src/gui/mainmenu/keyboard_main_menu.c \
	src/gui/mainmenu/settings_button.c \
	src/gui/mainmenu/left_game.c

##PAUSE MENU
COMMON_SRC += src/gui/pause/button/settings.c \
	src/gui/pause/button/continue.c \
	src/gui/pause/button/back_to_main.c \
	src/gui/pause/keyboard_pause_menu.c


COMMON_SRC += src/object/enemy/enemy_health.c \
	src/object/enemy/enemy_def.c \
	src/object/enemy/enemy_spawn.c \
	src/object/enemy/enemy_death_frames.c

##PLAYER HEALTH
COMMON_SRC += src/object/player/stats/health/set_health.c \
	src/object/player/stats/health/add_health.c \
	src/object/player/stats/health/remove_health.c \
	src/object/player/stats/health/set_max_health.c \
	src/object/player/stats/health/add_max_health.c \
	src/object/player/stats/health/remove_max_health.c

##PLAYER ARMOR
COMMON_SRC += src/object/player/stats/armor/set_armor.c \
	src/object/player/stats/armor/add_armor.c \
	src/object/player/stats/armor/remove_armor.c \
	src/object/player/stats/armor/set_max_armor.c \
	src/object/player/stats/armor/add_max_armor.c \
	src/object/player/stats/armor/remove_max_armor.c

##PLAYER STAMINA
COMMON_SRC += src/object/player/stats/stamina/set_stamina.c \
	src/object/player/stats/stamina/add_stamina.c \
	src/object/player/stats/stamina/remove_stamina.c \
	src/object/player/stats/stamina/set_max_stamina.c \
	src/object/player/stats/stamina/add_max_stamina.c \
	src/object/player/stats/stamina/remove_max_stamina.c

##PLAYER WALKSPEED
COMMON_SRC += src/object/player/stats/walkspeed/set_walkspeed.c \
	src/object/player/stats/walkspeed/add_walkspeed.c \
	src/object/player/stats/walkspeed/remove_walkspeed.c

COMMON_SRC += src/object/weapons/hit_scan.c \
	src/object/weapons/weapon_def.c

COMMON_SRC += src/score/score.c \
	src/score/scoreboard.c

COMMON_SRC += src/utils/check_env.c \
	src/utils/my_strlen.c \
	src/utils/my_strncmp.c

SRC = $(COMMON_SRC)
SRC += src/main.c

TEST_SRC = $(COMMON_SRC)
TEST_SRC += tests/test_health.c \
	tests/test_enemy_anim_full.c \
	tests/test_astar_heap.c \
	tests/test_astar_path.c \
	tests/test_astar.c \
	tests/test_astar_ctx.c \
	tests/test_sort_sprites.c \
	tests/test_is_wall.c \
	tests/test_check_env.c \
	tests/test_free.c \
	tests/test_armor.c \
	tests/test_stamina.c \
	tests/test_walkspeed_utils.c \
	tests/test_enemy_anim.c

OBJ = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(OBJ) -o $(NAME) $(LIB) $(CSFML_FLAGS) $(LDFLAGS)

coding-style:
	epiclang -o $(NAME) $(SRC) -Iinclude $(CSFML_FLAGS) $(LDFLAGS)

unit_tests: fclean
	gcc -o unit_tests $(TEST_SRC) $(CFLAGS) \
	--coverage -lcriterion $(CSFML_FLAGS) $(LDFLAGS)

tests_run: unit_tests
	find . -name "*.gcda" -delete
	./unit_tests

coverage: tests_run
	gcovr --exclude tests/ --exclude src/main.c \
	--exclude src/game_loop/ \
	--exclude src/gui/ \
	--exclude src/ai/ \
	--exclude src/controls/ \
	--exclude src/music/ \
	--exclude src/init/ \
	--exclude src/free/ \
	--exclude src/save/ \
	--exclude src/object/enemy/ \
	--exclude src/object/weapons/ \
	--exclude src/wolf3d.c \
	--exclude src/score/ \
	--gcov-ignore-errors=no_working_dir_found

clean:
	rm -f $(OBJ)
	find . -name "*.gcda" -delete
	find . -name "*.gcno" -delete
	rm -f unit_tests

bear: fclean
	bear -- make
	make fclean

fclean: clean
	rm -f $(NAME)

re: fclean all

debug: $(OBJ)
	$(CC) -o $(NAME) $(OBJ) $(CSFML_FLAGS) $(LDFLAGS) -fsanitize=address -g3


.SILENT: $(NAME) lib unit_tests tests_run coverage clean fclean
.PHONY: coding-style unit_tests tests_run coverage clean fclean

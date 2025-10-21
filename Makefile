OBJDIR = build/
SRCDIR = src/
CANVAS_FILES = canvas.c event.c
UTILS_FILES = utils.c
PARSE_FILES = parse.c tokenizer.c
GNL_FILES = get_next_line.c get_next_line_utils.c
MATH_FILES = matrices.c vec3.c
RENDER_FILES = camera_setup.c color_handler.c render.c sphere_intersection_check.c rays_handler.c plane_intersection_check.c cylinder_intersection_check.c
EVENT_HANDLE_FILES = zoom_out_in.c process_key_press.c camra_rotation.c camera_event.c camera_translation.c light_event.c light_rotation.c light_translation.c
SRC_FILES = main.c $(addprefix canvas/, $(CANVAS_FILES)) $(addprefix utils/, $(UTILS_FILES)) $(addprefix parse/, $(PARSE_FILES)) \
			$(addprefix gnl/, $(GNL_FILES)) $(addprefix math/, $(MATH_FILES)) $(addprefix render/, $(RENDER_FILES)) \
			$(addprefix event_handler/, $(EVENT_HANDLE_FILES))


SRCS = $(addprefix $(SRCDIR), $(SRC_FILES))
OBJS = $(SRCS:$(SRCDIR)%.c=$(OBJDIR)%.o)
BUILD_DIRS = $(sort $(dir $(OBJS)))

LIB = -Llib -lmlx -lft
SYS_LIBS = -lXext -lX11 -lm

CC = cc
CFLAGS = -Wall -Wextra -Werror -Iinclude -fsanitize=address
NAME = minirt

all: $(NAME)

$(NAME): $(OBJS)
	@$(CC) $(CFLAGS) $(OBJS) $(LIB) $(SYS_LIBS) -o $(NAME)
	@echo "Compiled $(NAME) successfully."

$(OBJDIR)%.o: $(SRCDIR)%.c | $(BUILD_DIRS)
	@$(CC) $(CFLAGS) -c $< -o $@
	@echo "Compiled $< to $@"

clean:
	@rm -rf $(OBJDIR)/*
	@echo "Cleaned object files."

fclean: clean
	@rm -f $(NAME)
	@echo "Removed executable."

re: fclean all

$(BUILD_DIRS):
	mkdir -p $@

.PHONY: all clean fclean re
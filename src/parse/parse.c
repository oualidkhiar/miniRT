/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Oukhiar <oukhiar@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 09:42:46 by hboutale          #+#    #+#             */
/*   Updated: 2025/10/15 18:17:26 by Oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parse.h"

char *print_token_type(int type)
{
    if (type == TOKEN_INTEGER)
        return ("TOKEN_INTEGER");
    else if (type == TOKEN_COMMA)
        return ("TOKEN_COMMA");
    else if (type == TOKEN_CAMERA)
        return ("TOKEN_CAMERA");
    else if (type == TOKEN_LIGHT)
        return ("TOKEN_LIGHT");
    else if (type == TOKEN_AMBIENT)
        return ("TOKEN_AMBIENT");
    else if (type == TOKEN_SPHERE)
        return ("TOKEN_SPHERE");
    else if (type == TOKEN_PLANE)
        return ("TOKEN_PLANE");
    else if (type == TOKEN_CYLINDER)
        return ("TOKEN_CYLINDER");
    else if (type == TOKEN_NEWLINE)
        return ("TOKEN_NEWLINE");
    else if (type == TOKNE_STRING)
        return ("TOKNE_STRING");
    else if (type == TOKEN_SLASH)
        return ("TOKEN_SLASH");
    else if (type == TOKEN_DOT)
        return ("TOKEN_DOT");
    else if (type == TOKEN_TXM)
        return ("TOKEN_TXM");
    else if (type == TOKEN_BUM)
        return ("TOKEN_BUM");
    else if (type == TOKEN_DOTDOT)
        return ("TOKEN_DOTDOT");
    else if (type == TOKEN_SPACE)
        return ("TOKEN_SPACE");
    else if (type == TOKEN_EOF)
        return ("TOKEN_EOF");
    else if (type == TOKEN_ERROR)
        return ("TOKEN_ERROR");
    else
        return ("UNKNOWN_TOKEN");
}

void print_line(void *line)
{
    printf("%s", (char *)line);
}

t_scene *parse_file(char *filename)
{
    int fd;
    t_list *lines;
    t_list *tokens;
    t_scene *scene;

    fd = open(filename, O_RDONLY);
    if (fd < 0)
    {
        ft_putendl_fd("Error opening file", 2);
        return (NULL);
    }
    lines = get_lines(fd);
    close(fd);
    if (!lines)
    {
        ft_putendl_fd("Error getting lines from file", 2);
        return (NULL);
    }
    tokens = get_tokens(lines);
    ft_lstclear(&lines, free);
    if (!tokens)
    {
        ft_putendl_fd("Error getting tokens from lines", 2);
        return (NULL);
    }
    scene = parse_tokens(tokens);
    ft_lstclear(&tokens, (void (*)(void *))free_token);
    if (!scene)
    {
        // ft_putendl_fd("Error parsing tokens", 2);
        return (NULL);
    }
    return (scene);
}

t_list *get_lines(int fd)
{
    t_list *lines;
    char *line;

    lines = NULL;
    line = get_next_line(fd);
    while (line)
    {
        if (line[0] != '\n' && line[0] != '#')
            ft_lstadd_back(&lines, ft_lstnew(line));
        else
            free(line);
        line = get_next_line(fd);
    }
    return (lines);
}

t_list *get_tokens(t_list *lines)
{
    t_tokenizer *tokenizer;
    t_list *tokens;

    tokenizer = init_tokenizer(lines);
    if (!tokenizer)
    {
        ft_putendl_fd("Error initializing tokenizer", 2);
        return (NULL);
    }
    tokens = tokenize(tokenizer);
    free_tokenizer(tokenizer);
    if (!tokens)
        return (NULL);
    print_tokens(tokens);
    return (tokens);
}

t_scene *new_scene()
{
    t_scene *scene;

    scene = malloc(sizeof(t_scene));
    if (!scene)
        return (NULL);
    scene->camera = NULL;
    scene->light = NULL;
    scene->ambient = NULL;
    scene->objects = NULL;
    return (scene);
}

// ---- recursive descent parser ----

void skip_spaces(t_parser *parser)
{
    while (match_token(parser, TOKEN_SPACE))
        ;
}

int parse_color(t_parser *parser, t_color *color)
{
    t_token *token;
    int r, g, b;

    token = expect_token(parser, TOKEN_INTEGER);
    if (!token)
        return (0);
    r = atoi(token->value);
    token = expect_token(parser, TOKEN_COMMA);
    if (!token)
        return (0);
    token = expect_token(parser, TOKEN_INTEGER);
    if (!token)
        return (0);
    g = atoi(token->value);
    token = expect_token(parser, TOKEN_COMMA);
    if (!token)
        return (0);
    token = expect_token(parser, TOKEN_INTEGER);
    if (!token)
        return (0);
    b = atoi(token->value);
    if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255)
    {
        ft_putendl_fd("Error: color values must be between 0 and 255", 2);
        return (0);
    }
    color->r = r / 255.0f;
    color->g = g / 255.0f;
    color->b = b / 255.0f;
    return (1);
}

int parse_position(t_parser *parser, float position[3])
{
    t_token *token;
    int i;
    i = 0;
    while (i < 3)
    {
        token = expect_token(parser, TOKEN_FLOAT);
        if (!token)
        {
            token = expect_token(parser, TOKEN_INTEGER);
            if (!token)
                return (0);
            position[i] = atoi(token->value);
        }
        else
        {
            position[i] = atof(token->value);
        }
        if (i < 2)
        {
            token = expect_token(parser, TOKEN_COMMA);
            if (!token)
                return (0);
        }
        i++;
    }
    return (1);
}

int parse_camera(t_parser *parser, t_scene *scene, t_camera *camera)
{
    t_token *token;

    if (scene->camera)
    {
        ft_putendl_fd("Error: multiple cameras defined", 2);
        return (0);
    }
    if (!expect_token(parser, TOKEN_CAMERA))
        return (0);
    token = expect_token(parser, TOKEN_SPACE);
    if (!token)
        return (0);
    // parse position
    if (!parse_position(parser, camera->position))
        return (0);
    token = expect_token(parser, TOKEN_SPACE);
    if (!token)
        return (0);
    // parse orientation
    if (!parse_position(parser, camera->orientation))
        return (0);
    token = expect_token(parser, TOKEN_SPACE);
    if (!token)
        return (0);
    token = expect_token(parser, TOKEN_INTEGER);
    if (!token)
        return (0);
    camera->fov = atof(token->value);
    scene->camera = camera;
    while (match_token(parser, TOKEN_SPACE))
        ;
    token = expect_token(parser, TOKEN_NEWLINE);
    if (!token)
        return (0);
    return (1);
}

int camera(t_parser *parser, t_scene *scene)
{
    t_camera *camera;

    camera = malloc(sizeof(t_camera));
    if (!camera)
    {
        ft_putendl_fd("Error allocating memory for camera", 2);
        return (0);
    }
    if (!parse_camera(parser, scene, camera))
    {
        free(camera);
        return (0);
    }
    return (1);
}

int parse_light(t_parser *parser, t_scene *scene, t_light *light)
{
    t_token *token;

    if (!expect_token(parser, TOKEN_LIGHT))
        return (0);
    token = expect_token(parser, TOKEN_SPACE);
    if (!token)
        return (0);
    // parse position
    if (!parse_position(parser, light->position))
        return (0);
    token = expect_token(parser, TOKEN_SPACE);
    if (!token)
        return (0);
    token = expect_token(parser, TOKEN_FLOAT);
    if (!token)
        return (0);
    light->intensity = atof(token->value);
    token = expect_token(parser, TOKEN_SPACE);
    if (!token)
        return (0);
    // parse color
    if (!parse_color(parser, &light->color))
        return (0);
    skip_spaces(parser);
    token = expect_token(parser, TOKEN_NEWLINE);
    if (!token)
        return (0);
    scene->light = light;
    return (1);
}

int light(t_parser *parser, t_scene *scene)
{
    t_light *light;
    if (scene->light)
    {
        ft_putendl_fd("Error: multiple lights defined", 2);
        return (0);
    }
    light = malloc(sizeof(t_light));
    if (!light)
    {
        ft_putendl_fd("Error allocating memory for light", 2);
        return (0);
    }
    if (!parse_light(parser, scene, light))
    {
        free(light);
        return (0);
    }
    return (1);
}

int parse_ambient_light(t_parser *parser, t_scene *scene, t_ambient *ambient)
{
    t_token *token;

    if (!expect_token(parser, TOKEN_AMBIENT))
        return (0);
    token = expect_token(parser, TOKEN_SPACE);
    if (!token)
        return (0);
    token = expect_token(parser, TOKEN_FLOAT);
    if (!token)
        return (0);
    ambient->intensity = atof(token->value);
    if (ambient->intensity < 0.0 || ambient->intensity > 1.0)
    {
        ft_putendl_fd("Error: ambient light intensity must be between 0.0 and 1.0", 2);
        return (0);
    }
    token = expect_token(parser, TOKEN_SPACE);
    if (!token)
        return (0);
    // parse color
    if (!parse_color(parser, &ambient->color))
        return (0);
    skip_spaces(parser);
    token = expect_token(parser, TOKEN_NEWLINE);
    if (!token)
        return (0);
    scene->ambient = ambient;
    return (1);
}

int ambient_light(t_parser *parser, t_scene *scene)
{
    t_ambient *ambient;

    if (scene->ambient)
    {
        ft_putendl_fd("Error: multiple ambient lights defined", 2);
        return (0);
    }
    ambient = malloc(sizeof(t_ambient));
    if (!ambient)
    {
        ft_putendl_fd("Error allocating memory for ambient light", 2);
        return (0);
    }
    if (!parse_ambient_light(parser, scene, ambient))
    {
        free(ambient);
        return (0);
    }
    return (1);
}

int parse_sphere(t_parser *parser, t_sphere *sphere)
{
    t_token *token;

    if (!expect_token(parser, TOKEN_SPHERE))
        return (0);
    token = expect_token(parser, TOKEN_SPACE);
    if (!token)
        return (0);
    // parse position
    if (!parse_position(parser, sphere->position))
        return (0);
    token = expect_token(parser, TOKEN_SPACE);
    if (!token)
        return (0);
    token = expect_token_number(parser);
    if (!token)
        return (0);
    sphere->radius = atof(token->value);
    if (sphere->radius <= 0.0)
    {
        ft_putendl_fd("Error: sphere radius must be greater than 0.0", 2);
        return (0);
    }
    token = expect_token(parser, TOKEN_SPACE);
    if (!token)
        return (0);
    // parse color
    if (!parse_color(parser, &sphere->color))
        return (0);
    skip_spaces(parser);
    token = expect_token(parser, TOKEN_NEWLINE);
    if (!token)
        return (0);
    return (1);
}

int pr_sphere(t_parser *parser, t_scene *scene)
{
    t_sphere *sphere;

    t_object *obj;
    obj = malloc(sizeof(t_object));
    if (!obj)
    {
        ft_putendl_fd("Error allocating memory for object", 2);
        return (0);
    }
    obj->type = SPHERE;
    sphere = malloc(sizeof(t_sphere));
    if (!sphere)
    {
        free(obj);
        ft_putendl_fd("Error allocating memory for sphere", 2);
        return (0);
    }
    if (!parse_sphere(parser, sphere))
    {
        free(obj);
        free(sphere);
        return (0);
    }
    obj->data = sphere;
    ft_lstadd_back(&scene->objects, ft_lstnew(obj));
    return (1);
}

int parse_plane(t_parser *parser, t_plane *plane)
{
    t_token *token;

    if (!expect_token(parser, TOKEN_PLANE))
        return (0);
    token = expect_token(parser, TOKEN_SPACE);
    if (!token)
        return (0);
    // parse point
    if (!parse_position(parser, plane->point))
        return (0);
    token = expect_token(parser, TOKEN_SPACE);
    if (!token)
        return (0);
    // parse normal
    if (!parse_position(parser, plane->normal))
        return (0);
    // validate normal vector
    if (plane->normal[0] < -1.0 || plane->normal[0] > 1.0 ||
        plane->normal[1] < -1.0 || plane->normal[1] > 1.0 ||
        plane->normal[2] < -1.0 || plane->normal[2] > 1.0)
    {
        ft_putendl_fd("Error: plane normal vector components must be between -1.0 and 1.0", 2);
        return (0);
    }
    token = expect_token(parser, TOKEN_SPACE);
    if (!token)
        return (0);
    // parse color
    if (!parse_color(parser, &plane->color))
        return (0);
    skip_spaces(parser);
    token = expect_token(parser, TOKEN_NEWLINE);
    if (!token)
        return (0);
    return (1);
}

int pr_plane(t_parser *parser, t_scene *scene)
{
    t_plane *plane;

    t_object *obj;
    obj = malloc(sizeof(t_object));
    if (!obj)
    {
        ft_putendl_fd("Error allocating memory for object", 2);
        return (0);
    }
    obj->type = PLANE;
    plane = malloc(sizeof(t_plane));
    if (!plane)
    {
        free(obj);
        ft_putendl_fd("Error allocating memory for plane", 2);
        return (0);
    }
    if (!parse_plane(parser, plane))
    {
        free(obj);
        free(plane);
        return (0);
    }
    obj->data = plane;
    ft_lstadd_back(&scene->objects, ft_lstnew(obj));
    return (1);
}

int parse_cylinder(t_parser *parser, t_cylinder *cylinder)
{
    t_token *token;

    if (!expect_token(parser, TOKEN_CYLINDER))
        return (0);
    token = expect_token(parser, TOKEN_SPACE);
    if (!token)
        return (0);
    // parse position
    if (!parse_position(parser, cylinder->position))
        return (0);
    token = expect_token(parser, TOKEN_SPACE);
    if (!token)
        return (0);
    // parse axis
    if (!parse_position(parser, cylinder->axis))
        return (0);
    // validate axis vector
    if (cylinder->axis[0] < -1.0 || cylinder->axis[0] > 1.0 ||
        cylinder->axis[1] < -1.0 || cylinder->axis[1] > 1.0 ||
        cylinder->axis[2] < -1.0 || cylinder->axis[2] > 1.0)
    {
        ft_putendl_fd("Error: cylinder axis vector components must be between -1.0 and 1.0", 2);
        return (0);
    }
    token = expect_token(parser, TOKEN_SPACE);
    if (!token)
        return (0);
    token = expect_token_number(parser);
    if (!token)
        return (0);
    cylinder->radius = atof(token->value);
    if (cylinder->radius <= 0.0)
    {
        ft_putendl_fd("Error: cylinder radius must be greater than 0.0", 2);
        return (0);
    }
    token = expect_token(parser, TOKEN_SPACE);
    if (!token)
        return (0);
    token = expect_token_number(parser);
    if (!token)
        return (0);
    cylinder->height = atof(token->value);
    if (cylinder->height <= 0.0)
    {
        ft_putendl_fd("Error: cylinder height must be greater than 0.0", 2);
        return (0);
    }
    token = expect_token(parser, TOKEN_SPACE);
    if (!token)
        return (0);
    // parse color
    if (!parse_color(parser, &cylinder->color))
        return (0);
    skip_spaces(parser);
    token = expect_token(parser, TOKEN_NEWLINE);
    if (!token)
        return (0);
    return (1);
}

int pr_cylinder(t_parser *parser, t_scene *scene)
{
    t_object *obj;
    t_cylinder *cylinder;
    obj = malloc(sizeof(t_object));
    if (!obj)
    {
        ft_putendl_fd("Error allocating memory for object", 2);
        return (0);
    }
    obj->type = CYLINDER;
    cylinder = malloc(sizeof(t_cylinder));
    if (!cylinder)
    {
        free(obj);
        ft_putendl_fd("Error allocating memory for cylinder", 2);
        return (0);
    }
    if (!parse_cylinder(parser, cylinder))
    {
        free(obj);
        free(cylinder);
        return (0);
    }
    obj->data = cylinder;
    ft_lstadd_back(&scene->objects, ft_lstnew(obj));
    return (1);
}

int parse_line(t_parser *parser, t_scene *scene)
{
    t_token *token;

    token = peek_token(parser);
    if (!token)
        return (0);
    if (token->type == TOKEN_CAMERA)
    {
        return camera(parser, scene);
    }
    else if (token->type == TOKEN_LIGHT)
    {
        return light(parser, scene);
    }
    else if (token->type == TOKEN_AMBIENT)
    {
        return (ambient_light(parser, scene));
    }
    else if (token->type == TOKEN_SPHERE)
    {
        return (pr_sphere(parser, scene));
    }
    else if (token->type == TOKEN_PLANE)
    {
        return (pr_plane(parser, scene));
    }
    else if (token->type == TOKEN_CYLINDER)
    {
        return (pr_cylinder(parser, scene));
    }
    ft_putendl_fd("Error: unknown identifier", 2);
    printf("Found token: %s\n", print_token_type(token->type));
    return (0);
}

void free_scene(t_scene *scene)
{
    if (scene)
    {
        if (scene->camera)
            free(scene->camera);
        if (scene->light)
            free(scene->light);
        if (scene->ambient)
            free(scene->ambient);
        if (scene->objects)
            ft_lstclear(&scene->objects, (void (*)(void *))free);
        // Free lights and objects if implemented
        free(scene);
    }
}

void print_scene(t_scene *scene)
{
    if (scene->camera)
    {
        printf("Camera:\n");
        printf("  Position: (%f, %f, %f)\n", scene->camera->position[0], scene->camera->position[1], scene->camera->position[2]);
        printf("  Orientation: (%f, %f, %f)\n", scene->camera->orientation[0], scene->camera->orientation[1], scene->camera->orientation[2]);
        printf("  FOV: %f\n", scene->camera->fov);
    }
    else
    {
        printf("No camera defined.\n");
    }
    if (scene->light)
    {
        t_light *light = scene->light;
        printf("Light:\n");
        printf("  Position: (%f, %f, %f)\n", light->position[0], light->position[1], light->position[2]);
        printf("  Intensity: %f\n", light->intensity);
        // printf("  Color: #%06X\n", light->color);
    
    }
    else
    {
        printf("No lights defined.\n");
    }
    if (scene->ambient)
    {
        printf("Ambient Light:\n");
        printf("  Intensity: %f\n", scene->ambient->intensity);
        // printf("  Color: #%06X\n", scene->ambient->color);
    }
    else
    {
        printf("No ambient light defined.\n");
    }

    if (scene->objects)
    {
        t_list *current = scene->objects;
        int i = 1;
        while (current)
        {
            t_object *obj = (t_object *)current->content;
            if (obj->type == SPHERE)
            {
                t_sphere *sphere = (t_sphere *)obj->data;
                printf("Object %d: Sphere\n", i++);
                printf("  Position: (%f, %f, %f)\n", sphere->position[0], sphere->position[1], sphere->position[2]);
                printf("  Radius: %f\n", sphere->radius);
                // printf("  Color: #%06X\n", sphere->color);
            }
            else if (obj->type == PLANE)
            {
                t_plane *plane = (t_plane *)obj->data;
                printf("Object %d: Plane\n", i++);
                printf("  Point: (%f, %f, %f)\n", plane->point[0], plane->point[1], plane->point[2]);
                printf("  Normal: (%f, %f, %f)\n", plane->normal[0], plane->normal[1], plane->normal[2]);
                // printf("  Color: #%06X\n", plane->color);
            }
            else if (obj->type == CYLINDER)
            {
                t_cylinder *cylinder = (t_cylinder *)obj->data;
                printf("Object %d: Cylinder\n", i++);
                printf("  Position: (%f, %f, %f)\n", cylinder->position[0], cylinder->position[1], cylinder->position[2]);
                printf("  Axis: (%f, %f, %f)\n", cylinder->axis[0], cylinder->axis[1], cylinder->axis[2]);
                printf("  Radius: %f\n", cylinder->radius);
                printf("  Height: %f\n", cylinder->height);
                // printf("  Color: #%06X\n", cylinder->color);
            }
            else
            {
                printf("Object %d: Unknown type\n", i++);
            }
            // Add cases for other object types (Plane, Cylinder) when implemented
            current = current->next;
        }
    }
    else
    {
        printf("No objects defined.\n");
    }
}

t_scene *parse_scene(t_parser *parser)
{
    t_scene *scene;

    scene = new_scene();
    if (!scene)
    {
        ft_putendl_fd("Error creating new scene", 2);
        return (NULL);
    }

    while (peek_token(parser)->type != TOKEN_EOF)
    {
        if (match_token(parser, TOKEN_NEWLINE) || match_token(parser, TOKEN_SPACE))
            continue;
        if (!parse_line(parser, scene))
        {
            // ft_putendl_fd("Error parsing line", 2);
            free_scene(scene);
            return (NULL);
        }
    }
    print_scene(scene);
    return (scene);
}

// ---- parser utilities ----

t_scene *parse_tokens(t_list *tokens)
{
    t_scene *scene;
    t_parser *parser;

    parser = init_parser(tokens);
    if (!parser)
    {
        ft_putendl_fd("Error initializing parser", 2);
        return (NULL);
    }
    scene = parse_scene(parser);
    free_parser(parser);
    if (!scene)
    {
        return (NULL);
    }
    return (scene);
}

t_parser *init_parser(t_list *tokens)
{
    t_parser *parser;

    parser = malloc(sizeof(t_parser));
    if (!parser)
        return (NULL);
    parser->tokens = tokens;
    parser->current = tokens;
    return (parser);
}

void free_parser(t_parser *parser)
{
    if (parser)
        free(parser);
}
t_token *peek_token(t_parser *parser)
{
    if (!parser || !parser->current)
        return (NULL);
    return ((t_token *)parser->current->content);
}

t_token *advance_token(t_parser *parser)
{
    t_token *token;

    if (!parser || !parser->current)
        return (NULL);
    token = (t_token *)parser->current->content;
    parser->current = parser->current->next;
    return (token);
}

int match_token(t_parser *parser, t_token_type type)
{
    t_token *token;

    token = peek_token(parser);
    if (token && token->type == type)
    {
        advance_token(parser);
        return (1);
    }
    return (0);
}

t_token *expect_token_number(t_parser *parser)
{
    t_token *token;

    token = peek_token(parser);
    if (token && token->type == TOKEN_INTEGER)
    {
        return advance_token(parser);
    }
    else if (token && token->type == TOKEN_FLOAT)
    {
        return advance_token(parser);
    }
    // ft_putendl_fd("Unexpected token", 2);
    // if (token && token->value)
    //     ft_putendl_fd(token->value, 2);
    return (NULL);
}

t_token *expect_token(t_parser *parser, t_token_type type)
{
    t_token *token;

    token = peek_token(parser);
    if (token && token->type == type)
    {
        return advance_token(parser);
    }
    // ft_putendl_fd("Unexpected token", 2);
    // if (token && token->value)
    //     ft_putendl_fd(token->value, 2);
    return (NULL);
}

t_token *peek_next(t_parser *parser)
{
    t_list *token;

    token = parser->current;
    if (token && token->next)
        return (token->next->content);
    return (NULL);
}
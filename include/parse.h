/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hboutale <hboutale@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 09:43:59 by hboutale          #+#    #+#             */
/*   Updated: 2025/09/30 21:14:37 by hboutale         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSE_H
#define PARSE_H

#include "get_next_line.h"
#include "rt.h"
#include "libft.h"
#include "utils.h"
#include <stdio.h>
#include <fcntl.h>

typedef enum e_token_type
{
    TOKEN_CAMERA,
    TOKEN_LIGHT,
    TOKEN_AMBIENT,

    TOKEN_SPHERE,
    TOKEN_PLANE,
    TOKEN_CYLINDER,

    TOKEN_INTEGER,
    TOKEN_FLOAT,
    TOKNE_STRING,
    TOKEN_COMMA,
    TOKEN_SLASH,
    TOKEN_DOTDOT,
    TOKEN_SPACE,
    TOKEN_DOT,

    TOKEN_TXM,
    TOKEN_BUM,

    TOKEN_NEWLINE,
    TOKEN_EOF,
    TOKEN_ERROR
} t_token_type;



typedef struct s_token
{
    t_token_type type;
    char *value;
} t_token;

typedef struct s_tokenizer
{
    t_list *lines;
    size_t i;
    size_t start;
} t_tokenizer;

typedef struct s_parser
{
    t_list *tokens;
    t_list *current;
} t_parser;


t_list *get_lines(int fd);
t_scene *parse_file(char *filename);
// t_scene *parse_lines(t_list *lines);
t_list *get_tokens(t_list *lines);
t_scene *parse_tokens(t_list *tokens);
t_parser *init_parser(t_list *tokens);
void free_parser(t_parser *parser);
t_token *peek_token(t_parser *parser);
t_token *advance_token(t_parser *parser);
int match_token(t_parser *parser, t_token_type type);
t_token *expect_token(t_parser *parser, t_token_type type);
t_token *expect_token_number(t_parser *parser);
// Tokenizer functions
t_tokenizer *init_tokenizer(t_list *lines);
void free_token(t_token *token);
void free_tokenizer(t_tokenizer *tokenizer);
t_token *new_token(t_token_type type, char *value);
char advance(t_tokenizer *tk);
int is_eof(t_tokenizer *tk);
char peek(t_tokenizer *tk);
t_list *tokenize(t_tokenizer *tk);
t_token *next_token(t_tokenizer *tk);
void print_tokens(t_list *tokens);
#endif
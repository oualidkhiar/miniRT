/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Oukhiar <oukhiar@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/28 09:53:10 by hboutale          #+#    #+#             */
/*   Updated: 2025/10/15 18:17:15 by Oukhiar          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parse.h"

t_tokenizer *init_tokenizer(t_list *lines)
{
    t_tokenizer *tokenizer;

    tokenizer = malloc(sizeof(t_tokenizer));
    if (!tokenizer)
        return (NULL);
    tokenizer->lines = lines;
    tokenizer->i = 0;
    tokenizer->start = 0;
    return (tokenizer);
}

void free_token(t_token *token)
{
    if (token)
    {
        if (token->value)
            free(token->value);
        free(token);
    }
}

void free_tokenizer(t_tokenizer *tokenizer)
{
    if (tokenizer)
        free(tokenizer);
}

t_token *new_token(t_token_type type, char *value)
{
    t_token *token;

    token = malloc(sizeof(t_token));
    if (!token)
        return (NULL);
    token->type = type;
    token->value = value;
    return (token);
}

char advance(t_tokenizer *tk)
{
    char *line;

    if (!tk || !tk->lines)
        return ('\0');
    line = (char *)tk->lines->content;
    return (line[tk->i++]);
}

int is_eof(t_tokenizer *tk)
{
    return (tk->lines == NULL);
}

char peek(t_tokenizer *tk)
{
    char *line;
    if (!tk || !tk->lines)
        return ('\0');
    if (tk->i >= ft_strlen(tk->lines->content))
        return ('\0');
    line = (char *)tk->lines->content;
    return (line[tk->i]);
}

char peek_ahead(t_tokenizer *tk, size_t n)
{
    char *line;
    if (!tk || !tk->lines)
        return ('\0');
    if (tk->i + n >= ft_strlen(tk->lines->content))
        return ('\0');
    line = (char *)tk->lines->content;
    return (line[tk->i + 1]);
}

t_list *tokenize(t_tokenizer *tk)
{
    t_list *tokens;
    t_token *token;

    tokens = NULL;
    while (!is_eof(tk))
    {
        tk->start = tk->i;
        token = next_token(tk);
        if (token)
        {
            if (token->type == TOKEN_ERROR)
            {
                ft_putendl_fd("Tokenizer error:", 2);
                if (token->value)
                    ft_putendl_fd(token->value, 2);
                free_token(token);
                ft_lstclear(&tokens, (void (*)(void *))free_token);
                return (NULL);
            }
            ft_lstadd_back(&tokens, ft_lstnew(token));
        }
    }
    ft_lstadd_back(&tokens, ft_lstnew(new_token(TOKEN_EOF, NULL)));
    return (tokens);
}

t_token *next_token(t_tokenizer *tk)
{
    char *line;
    char *value;
    char c;

    if (!tk || !tk->lines)
        return (NULL);
    line = (char *)tk->lines->content;
    c = advance(tk);
    if (c == '#')
    {
        tk->lines = tk->lines->next;
        tk->i = 0;
        return (NULL);
    }
    if (c == '\0' || c == '\n')
    {
        tk->lines = tk->lines->next;
        tk->i = 0;
        return (new_token(TOKEN_NEWLINE, NULL));
    }
    if (c == ' ' || c == '\t')
    {
        while (peek(tk) == ' ' || peek(tk) == '\t')
            advance(tk);
        return (new_token(TOKEN_SPACE, NULL));
    }
    if (c == ',')
    {
        return (new_token(TOKEN_COMMA, NULL));
    }
    if (c == ':')
    {
        return (new_token(TOKEN_DOTDOT, NULL));
    }
    if (c == '/')
    {
        return (new_token(TOKEN_SLASH, NULL));
    }
    if (c == '.')
    {
        return (new_token(TOKEN_DOT, NULL));
    }
    if (ft_isalpha(c))
    {
        // match alpha num and . /
        while (ft_isprint(peek(tk)) && peek(tk) != ' ')
            advance(tk);
        value = ft_substr(&line[tk->start], 0, tk->i - tk->start);
        if (ft_strcmp(value, "C") == 0)
            return (new_token(TOKEN_CAMERA, value));
        else if (ft_strcmp(value, "L") == 0)
            return (new_token(TOKEN_LIGHT, value));
        else if (ft_strcmp(value, "A") == 0)
            return (new_token(TOKEN_AMBIENT, value));
        else if (ft_strcmp(value, "sp") == 0)
            return (new_token(TOKEN_SPHERE, value));
        else if (ft_strcmp(value, "pl") == 0)
            return (new_token(TOKEN_PLANE, value));
        else if (ft_strcmp(value, "cy") == 0)
            return (new_token(TOKEN_CYLINDER, value));
        else if (ft_strncmp(value, "txm", 3) == 0)
            return (new_token(TOKEN_TXM, value));
        else if (ft_strncmp(value, "bum", 3) == 0)
            return (new_token(TOKEN_BUM, value));

        return (new_token(TOKNE_STRING, value));
    }
    if (c == '-' || c == '+')
    {
        int type = TOKEN_INTEGER;
        while (ft_isdigit(peek(tk)))
            advance(tk);
        if (tk->start == tk->i - 1)
            return (new_token(TOKEN_ERROR, ft_strjoin("Unexpected character ", (char[]){c, '\0'})));
        if (peek(tk) == '.' && ft_isdigit(peek_ahead(tk, 1)))
        {
            advance(tk);
            type = TOKEN_FLOAT;
            while (ft_isdigit(peek(tk)))
                advance(tk);
        }
        value = ft_substr(&line[tk->start], 0, tk->i - tk->start);
        return (new_token(type, value));
    }
    if (ft_isdigit(c))
    {
        int type = TOKEN_INTEGER;
        while (ft_isdigit(peek(tk)))
            advance(tk);
        if (peek(tk) == '.' && ft_isdigit(peek_ahead(tk, 1)))
        {
            type = TOKEN_FLOAT;
            advance(tk);
            while (ft_isdigit(peek(tk)))
                advance(tk);
        }
        value = ft_substr(&line[tk->start], 0, tk->i - tk->start);
        return (new_token(type, value));
    }
    return (new_token(TOKEN_ERROR, ft_strjoin("Unexpected character ", (char[]){c, '\0'})));
}

void print_tokens(t_list *tokens)
{
    t_list *current;
    t_token *token;

    current = tokens;
    while (current)
    {
        token = (t_token *)current->content;
        if (token->type == TOKEN_INTEGER)
            printf("%s", token->value);
        else if (token->type == TOKEN_FLOAT)
            printf("%s", token->value);
        else if (token->type == TOKEN_COMMA)
            printf(",");
        else if (token->type == TOKEN_CAMERA)
            printf("C");
        else if (token->type == TOKEN_LIGHT)
            printf("L");
        else if (token->type == TOKEN_AMBIENT)
            printf("A");
        else if (token->type == TOKEN_SPHERE)
            printf("sp");
        else if (token->type == TOKEN_PLANE)
            printf("pl");
        else if (token->type == TOKEN_CYLINDER)
            printf("cy");
        else if (token->type == TOKEN_NEWLINE)
            printf("\n");
        else if (token->type == TOKNE_STRING)
            printf("%s", token->value);
        else if (token->type == TOKEN_SLASH)
            printf("/");
        else if (token->type == TOKEN_DOT)
            printf(".");
        else if (token->type == TOKEN_TXM)
            printf("txm");
        else if (token->type == TOKEN_BUM)
            printf("bum");
        else if (token->type == TOKEN_DOTDOT)
            printf(":");
        else if (token->type == TOKEN_SPACE)
            printf(" ");
        else if (token->type == TOKEN_EOF)
            printf("EOF\n");
        else
            printf("UNKNOWN TOKEN %d", token->type);
        current = current->next;
    }
}
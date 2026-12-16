
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "html.h"

static int ch;
static HtmlToken token;
static char *string;

static int current_row = 1;
static int current_col = 1;
static int prev_row = 1;
static int prev_col = 1;

static int level = 0;
/* static HtmlElement *current_element; */
static Html *html;

/* --- Prototypes --- */


/* --- Code --- */
Html *init_html(const char *html_file)
{
	HtmlElement *body, *head;

	html = malloc(sizeof(Html));

	body = malloc(sizeof(HtmlElement));
	head = malloc(sizeof(HtmlElement));

	if (!html || !body || !head) {
		fprintf(stderr, "[HTML]: Error initializing html, body or head variables with malloc\n");
		exit(1);
	}

	html->body = body;
	html->head = head;

	html->file = fopen(html_file, "r");

	return html;
}

/* --- Scanner Section --- */
char get_token() {
	ch = fgetc(html->file);
	if (ch == EOF) {

	} else if (ch == '\n') {
		current_row++;
		current_col = 1;
	} else {
		current_col++;
	}
	return ch;
}

HtmlToken next_token()
{
	char c;
	int i;
	int temp_size;
	char *temp;

	get_token();
	while(isspace(ch)) get_token();
	
	prev_col = current_col;
	prev_row = current_row;

	if (isalpha(ch)) {
		token = HTML_ID;
	}

	if (ch == '\'' || ch == '"' || ch == '`') {
		c = ch;
		temp_size = 1024;
		temp = malloc(temp_size);
		
		i = 0;
		while ((ch = get_token()) != EOF) {
			if (ch == c) { ch = fgetc(html->file); break; }
			
			if (i >= temp_size) {
				temp_size *= 2;
				temp = realloc(temp, temp_size);
			}
			
			if (ch == '\\') {
				temp[i++] = '\\';
				ch = get_token();
				if (ch == c) { temp[i++] = ch; continue; }
			}

			temp[i++] = ch;
		}

		temp[i++] = '\0';

		temp_size = i;
		string = malloc(temp_size);
		
		for (i = 0; i < temp_size; i++) {
			string[i] = temp[i];
		}

		string[i] = '\0';
		free(temp);
		token = HTML_STRING;
		return token;
	}


	switch (ch) {
		case '<':
			
			token = HTML_LT;
			break;
		case '>':
			token = HTML_GT;
			break;
		case '/':
			token = HTML_SLASH;
			break;
		case '=':
			token = HTML_EQ;
			break;
		case EOF:
			token = HTML_EOF;
			break;
		case '\n':
			token = next_token();
			break;
	}

	return token;
}

/* --- Parser Section --- */
void expect(HtmlToken expect)
{
	if (token == expect) {
		token = next_token();
		return;
	} else {
		fprintf(stderr, "[HTML][r: %d, c: %d]: Expected token <> but got token <>\n", prev_row, prev_col);
		exit(1);
	}
}

void parse_end()
{
	expect(HTML_LT);
	expect(HTML_SLASH);
	expect(HTML_ID);
	expect(HTML_GT);
}

void parse_attr()
{
	expect(HTML_ID);
	expect(HTML_EQ);
	expect(HTML_STRING);
}

void parse_tag()
{
	expect(HTML_LT);
	if (token == HTML_SLASH) {
		parse_end();
		level -= 1;
		return;
	}
	level += 1;
	expect(HTML_ID);
	while (token == HTML_ID) {
		parse_attr();
	}
	expect(HTML_GT);
}

void parse_content()
{
	/* TODO: Parse for text or for tags and then for tags in the text */
	while (token != HTML_LT) continue;
}

void run_html(Html *html)
{
	printf("pointer: %p\n", (void *)html);
	while ((token = next_token()) != HTML_EOF) {
		if (token == HTML_LT) {
			parse_tag();
		} else {
			parse_content();
		}
	}
}


/* --- Symbol Table --- */

/* --- Help --- */
char *token_to_string(HtmlToken _token)
{
	char *array[] = {
		"=", "EOF", ">", "ID", "<", "/", "STRING"
	};
	return array[_token];
}

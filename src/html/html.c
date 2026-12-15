
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "html.h"

static int ch;
static HtmlToken token;
static char *string;

Html *init_html(const char *html_file)
{
	Html *html;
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

	return html;
}

/* --- Scanner Section --- */
HtmlToken next_token(Html *html)
{
	char c = NULL;
	int i;

	while(isspace(ch = fgetc(html->file))) continue;

	if (isalpha(ch)) {
		token = HTML_ID;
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
			token = next_token(html);
			break;
		case '\'':
			c = '\'';
		case '"':
			if (!c) c = '"';
		case '`':
			if (!c) c = '`';
			temp_size = 1024;
			temp = malloc(temp_size);
			
			i = 0;
			while ((ch = fgetc(html->file)) != EOF) {
				if (ch = c) { ch = fgetc(html->file); break; }
				
				if (i >= temp_size) {
					temp_size *= 2;
					temp = realloc(temp_size, temp);
				}
				
				if (ch == '\\') {
					temp[i++] = '\\';
					ch = fgetc(html->file);
					if (ch == c) { temp[i++] = ch; continue; }
				}

				temp[i++];
				i++;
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
			break;
	}

	return token;
}

/* --- Parser Section --- */
void expect(HtmlToken expect)
{
	if (token == expect) {
		token = next_token(html);
		return;
	} else {
		fprintf(stderr, "[HTML]: Expected token <> but got token <>\n");
		exit(1);
	}
}

void parse_tag()
{
	expect(HTML_LT);
	expect(HTML_ID);
	while (token == HTML_ID) {
		parse_attr();
	}
	expect(HTML_GT);
}

void parse_attr()
{
	expect(HTML_ID);
	expect(HTML_EQ);
	expect(HTML_STRING);
}

void parse_content()
{
	/* TODO: Parse for text or for tags and then for tags in the text */
	return;
}

void parse_end()
{
	expect(HTML_LT);
	expect(HTML_SLASH);
	expect(HTML_ID);
	expect(HTML_GT);
}


void html_run(Html *html)
{
	while ((token = next_token(html)) != HTML_EOF) {
		if (token == HTML_LT) {
			parse_content();
		} else {
			parse_tag();
			parse_content();
			parse_end();
		}
	}
}


/* --- Symbol Table --- */


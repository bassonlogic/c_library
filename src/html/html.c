
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "html.h"

Html *init_html(const char *html_file)
{
	Html *html;
	HtmlElement *body, *head;

	html = malloc(sizeof(Html));

	body = malloc(sizeof(HtmlElement));
	head = malloc(sizeof(HtmlElement));

	if (!html || !body || !head) {
		fprintf(stderr, "[HTML]: Error initializing html, body or head variables with malloc\n");
		return null;
	}

	html->body = body;
	html->head = head;

	return html;
}

void html_run(Html *html)
{
	HtmlToken token;

	while ((token = next_token(html)) != HTML_EOF) {
		parse_tag();
		parse_content();
		parse_end();
	}
}

/* --- Scanner Section --- */
HtmlToken next_token(Html *html)
{
	int ch;

	HtmlToken token;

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
	}

	return token;
}

/* --- Parser Section --- */
void parse_tag()
{

}

void parse_attr()
{

}

void parse_content()
{

}

void parse_end()
{

}

/* --- Symbol Table --- */


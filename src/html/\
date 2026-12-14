
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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

/* --- Scanner Section --- */
void next_token()
{

}

/* --- Parser Section --- */
void parse_tag()
{

}

void parse_attr()
{

}

void parse_end()
{

}

/* --- Symbol Table --- */


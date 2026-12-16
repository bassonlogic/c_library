#ifndef HTML_H
#define HTML_H

#include <stdio.h>

typedef enum {
	HTML_EQ,
	HTML_EOF,
	HTML_GT,
	HTML_ID,
	HTML_LT,
	HTML_SLASH,
	HTML_STRING
} HtmlToken;

typedef struct {
	char *key;
	void *value;
} HtmlAttr;

struct HtmlElement {
	struct HtmlElement *parent;
	struct HtmlElement **children;
	HtmlAttr *attr;
	char *type;
	char *text;
};

typedef struct HtmlElement HtmlElement;

typedef struct {
	HtmlElement *head;
	HtmlElement *body;
	FILE *file;
} Html;

Html *init_html(const char *html_file);
void run_html(Html *html);

#endif

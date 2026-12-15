#ifndef HTML_H
#define HTML_H

#include <stdio.h>

typedef enum {
	HTML_EQ,
	HTML_GT,
	HTML_ID,
	HTML_LT,
	HTML_QUOTE,
	HTML_SLASH,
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

void html_init(const char *html_file);


#endif

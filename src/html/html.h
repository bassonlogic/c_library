#ifndef HTML_H
#define HTML_H

typedef struct {
	char *key;
	void *value;
} HtmlAttr;

struct HtmlElement {
	struct HtmlElement *parent;
	struct HtmlElement **children;
	HtmlAttr *attr;
};

typedef struct HtmlElement HtmlElement;

typedef struct {
	HtmlElement *head;
	HtmlElement *body;
} Html;

void html_init(const char *html_file);


#endif

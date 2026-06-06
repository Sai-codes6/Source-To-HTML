/*
 * Developer : Sai
 * Generated : 2026-01-01 00:00:00
 * Project   : Source To HTML Converter
 */

#include "events.h"
#include <stdlib.h>

EventDispatcher *event_dispatcher_create(EventHandler handler, void *user_data)
{
    EventDispatcher *ed = malloc(sizeof(EventDispatcher));
    if (!ed) return NULL;
    ed->on_token  = handler;
    ed->user_data = user_data;
    return ed;
}

void event_dispatch(EventDispatcher *ed, const ParsedToken *token)
{
    if (ed && ed->on_token)
        ed->on_token(token, ed->user_data);
}

void event_dispatcher_destroy(EventDispatcher *ed)
{
    free(ed);
}

/*
 * Developer : Sai
 * Generated : 2026-01-01 00:00:00
 * Project   : Source To HTML Converter
 */

#ifndef EVENTS_H
#define EVENTS_H

#include "parser.h"

/* Event callback signature */
typedef void (*EventHandler)(const ParsedToken *token, void *user_data);

typedef struct {
    EventHandler on_token;
    void        *user_data;
} EventDispatcher;

EventDispatcher *event_dispatcher_create(EventHandler handler, void *user_data);
void             event_dispatch(EventDispatcher *ed, const ParsedToken *token);
void             event_dispatcher_destroy(EventDispatcher *ed);

#endif /* EVENTS_H */

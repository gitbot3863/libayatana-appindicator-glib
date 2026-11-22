#ifndef __APP_INDICATOR_ENUM_TYPES_H__
#define __APP_INDICATOR_ENUM_TYPES_H__

#include <glib-object.h>

G_BEGIN_DECLS

GType app_indicator_category_get_type (void) G_GNUC_CONST;
#define APP_INDICATOR_TYPE_INDICATOR_CATEGORY (app_indicator_category_get_type ())
GType app_indicator_status_get_type (void) G_GNUC_CONST;
#define APP_INDICATOR_TYPE_INDICATOR_STATUS (app_indicator_status_get_type ())

G_END_DECLS

#endif


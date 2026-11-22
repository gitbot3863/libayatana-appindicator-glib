#include "ayatana-appindicator-enum-types.h"
#include "ayatana-appindicator.h"

/**
    app_indicator_category_get_type:

    Builds a GLib type for the #AppIndicatorCategory enumeration.

    Return value: A unique #GType for the #AppIndicatorCategory enum.
*/
GType app_indicator_category_get_type (void)
{
    static GType eType = 0;

    if (G_UNLIKELY (eType == 0))
    {
        static const GEnumValue lValues[] =
        {
            {APP_INDICATOR_CATEGORY_APPLICATION_STATUS,  "APP_INDICATOR_CATEGORY_APPLICATION_STATUS", "ApplicationStatus"},
            {APP_INDICATOR_CATEGORY_COMMUNICATIONS,  "APP_INDICATOR_CATEGORY_COMMUNICATIONS", "Communications"},
            {APP_INDICATOR_CATEGORY_SYSTEM_SERVICES,  "APP_INDICATOR_CATEGORY_SYSTEM_SERVICES", "SystemServices"},
            {APP_INDICATOR_CATEGORY_HARDWARE,  "APP_INDICATOR_CATEGORY_HARDWARE", "Hardware"},
            {APP_INDICATOR_CATEGORY_OTHER,  "APP_INDICATOR_CATEGORY_OTHER", "Other"},
            {0, NULL, NULL}
        };

        const gchar *sCategory = g_intern_static_string ("AppIndicatorCategory");
        eType = g_enum_register_static (sCategory, lValues);
    }

    return eType;
}
/**
    app_indicator_status_get_type:

    Builds a GLib type for the #AppIndicatorStatus enumeration.

    Return value: A unique #GType for the #AppIndicatorStatus enum.
*/
GType app_indicator_status_get_type (void)
{
    static GType eType = 0;

    if (G_UNLIKELY (eType == 0))
    {
        static const GEnumValue lValues[] =
        {
            {APP_INDICATOR_STATUS_PASSIVE,  "APP_INDICATOR_STATUS_PASSIVE", "Passive"},
            {APP_INDICATOR_STATUS_ACTIVE,  "APP_INDICATOR_STATUS_ACTIVE", "Active"},
            {APP_INDICATOR_STATUS_ATTENTION,  "APP_INDICATOR_STATUS_ATTENTION", "NeedsAttention"},
            {0, NULL, NULL}
        };

        const gchar *sStatus = g_intern_static_string ("AppIndicatorStatus");
        eType = g_enum_register_static (sStatus, lValues);
    }

    return eType;
}

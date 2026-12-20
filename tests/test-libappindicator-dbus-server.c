#include <ayatana-appindicator.h>

static GMainLoop *m_pMainLoop = NULL;

gboolean onKill (gpointer pData G_GNUC_UNUSED)
{
    g_main_loop_quit (m_pMainLoop);

    return FALSE;
}

gint main (gint argc G_GNUC_UNUSED, gchar * argv[] G_GNUC_UNUSED)
{
    AppIndicator *pIndicator = app_indicator_new ("my-id", "my-icon-name", APP_INDICATOR_CATEGORY_APPLICATION_STATUS);
    app_indicator_set_status (pIndicator, APP_INDICATOR_STATUS_ACTIVE);
    app_indicator_set_attention_icon (pIndicator, "my-attention-icon-name", NULL);
    app_indicator_set_tooltip (pIndicator, "my-icon-name", "tooltip-title", "tooltip-description");

    GSimpleActionGroup *pActions = g_simple_action_group_new ();
    GSimpleAction *pSimpleAction = g_simple_action_new ("test", NULL);
    g_action_map_add_action (G_ACTION_MAP (pActions), G_ACTION (pSimpleAction));
    g_object_unref (pSimpleAction);
    GMenu *pMenu = g_menu_new ();
    GMenuItem *pItem = g_menu_item_new ("Test", "indicator.test");
    g_menu_append_item (pMenu, pItem);
    g_object_unref (pItem);

    app_indicator_set_menu (pIndicator, pMenu);
    g_object_unref (pMenu);
    app_indicator_set_actions (pIndicator, pActions);
    g_object_unref (pActions);
    g_timeout_add_seconds (2, onKill, NULL);
    m_pMainLoop = g_main_loop_new (NULL, FALSE);
    g_main_loop_run (m_pMainLoop);
    g_object_unref (G_OBJECT (pIndicator));

    g_debug ("Quiting");

    return 0;
}

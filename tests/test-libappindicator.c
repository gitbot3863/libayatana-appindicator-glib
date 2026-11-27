#include <ayatana-appindicator.h>

void onStatus (AppIndicator *pIndicator G_GNUC_UNUSED, gchar *sStatus G_GNUC_UNUSED, gboolean *bActivated)
{
    *bActivated = TRUE;
}

void onSignal (AppIndicator *pIndicator G_GNUC_UNUSED, gboolean *bActivated)
{
    *bActivated = TRUE;
}

void propSignals (void)
{
    AppIndicator *pIndicator = app_indicator_new ("test-app-indicator", "indicator-messages", APP_INDICATOR_CATEGORY_APPLICATION_STATUS);

    g_assert (pIndicator != NULL);

    gboolean bSignaled = FALSE;
    gulong nHandler = 0;
    nHandler = g_signal_connect (G_OBJECT (pIndicator), "new-icon", G_CALLBACK (onSignal), &bSignaled);

    g_assert (nHandler != 0);

    nHandler = g_signal_connect (G_OBJECT (pIndicator), "new-attention-icon", G_CALLBACK (onSignal), &bSignaled);

    g_assert (nHandler != 0);

    nHandler = g_signal_connect (G_OBJECT (pIndicator), "new-status", G_CALLBACK (onStatus), &bSignaled);

    g_assert (nHandler != 0);

    bSignaled = FALSE;
    app_indicator_set_icon (pIndicator, "bob", NULL);

    g_assert (bSignaled);

    bSignaled = FALSE;
    app_indicator_set_icon (pIndicator, "bob", NULL);

    g_assert (!bSignaled);

    bSignaled = FALSE;
    app_indicator_set_icon (pIndicator, "al", NULL);

    g_assert (bSignaled);

    bSignaled = FALSE;
    app_indicator_set_attention_icon (pIndicator, "bob", NULL);

    g_assert (bSignaled);

    bSignaled = FALSE;
    app_indicator_set_attention_icon (pIndicator, "bob", NULL);

    g_assert (!bSignaled);

    bSignaled = FALSE;
    app_indicator_set_attention_icon (pIndicator, "al", NULL);

    g_assert (bSignaled);

    bSignaled = FALSE;
    app_indicator_set_status (pIndicator, APP_INDICATOR_STATUS_PASSIVE);

    g_assert (!bSignaled);

    bSignaled = FALSE;
    app_indicator_set_status (pIndicator, APP_INDICATOR_STATUS_ACTIVE);

    g_assert (bSignaled);

    bSignaled = FALSE;
    app_indicator_set_status (pIndicator, APP_INDICATOR_STATUS_ACTIVE);

    g_assert(!bSignaled);

    bSignaled = FALSE;
    app_indicator_set_status (pIndicator, APP_INDICATOR_STATUS_ATTENTION);

    g_assert (bSignaled);
}

void initSetProps (void)
{
    AppIndicator *pIndicator = app_indicator_new ("my-id", "my-name", APP_INDICATOR_CATEGORY_APPLICATION_STATUS);
    g_assert (pIndicator != NULL);
    app_indicator_set_status (pIndicator, APP_INDICATOR_STATUS_ACTIVE);
    app_indicator_set_attention_icon (pIndicator, "my-attention-name", NULL);
    app_indicator_set_title (pIndicator, "My Title");
    const gchar *sId = app_indicator_get_id (pIndicator);
    gint nCompare = g_strcmp0 ("my-id", sId);

    g_assert (!nCompare);

    const gchar *sIcon = app_indicator_get_icon (pIndicator);
    nCompare = g_strcmp0 ("my-name", sIcon);

    g_assert (!nCompare);

    const gchar *sAttentionIcon = app_indicator_get_attention_icon (pIndicator);
    nCompare = g_strcmp0 ("my-attention-name", sAttentionIcon);

    g_assert (!nCompare);

    const gchar *sTitle = app_indicator_get_title (pIndicator);
    nCompare = g_strcmp0 ("My Title", sTitle);

    g_assert (!nCompare);

    AppIndicatorStatus nStatus = app_indicator_get_status (pIndicator);

    g_assert (nStatus == APP_INDICATOR_STATUS_ACTIVE);

    AppIndicatorCategory nCategory = app_indicator_get_category (pIndicator);

    g_assert (nCategory == APP_INDICATOR_CATEGORY_APPLICATION_STATUS);

    g_object_unref (G_OBJECT (pIndicator));
}

void initProps (void)
{
    AppIndicator *pIndicator = app_indicator_new ("my-id", "my-name", APP_INDICATOR_CATEGORY_APPLICATION_STATUS);
    app_indicator_set_status (pIndicator, APP_INDICATOR_STATUS_ACTIVE);
    app_indicator_set_attention_icon (pIndicator, "my-attention-name", NULL);

    g_assert (pIndicator != NULL);

    const gchar *sId = app_indicator_get_id (pIndicator);
    gint nCompare = g_strcmp0 ("my-id", sId);

    g_assert (!nCompare);

    const gchar *sIcon = app_indicator_get_icon (pIndicator);
    nCompare = g_strcmp0 ("my-name", sIcon);

    g_assert (!nCompare);

    const gchar *sAttentionIcon = app_indicator_get_attention_icon (pIndicator);
    nCompare = g_strcmp0 ("my-attention-name", sAttentionIcon);

    g_assert (!nCompare);

    AppIndicatorStatus nStatus = app_indicator_get_status (pIndicator);

    g_assert (nStatus == APP_INDICATOR_STATUS_ACTIVE);

    AppIndicatorCategory nCategory = app_indicator_get_category (pIndicator);

    g_assert (nCategory == APP_INDICATOR_CATEGORY_APPLICATION_STATUS);

    g_object_unref (G_OBJECT (pIndicator));
}

void init (void)
{
    AppIndicator *pIndicator = app_indicator_new ("my-id", "my-name", APP_INDICATOR_CATEGORY_APPLICATION_STATUS);

    g_assert (pIndicator != NULL);

    g_object_unref (G_OBJECT (pIndicator));
}

void setLabel (void)
{
    AppIndicator *pIndicator = app_indicator_new ("my-id", "my-name", APP_INDICATOR_CATEGORY_APPLICATION_STATUS);

    g_assert (pIndicator != NULL);

    const gchar *sLabel = app_indicator_get_label (pIndicator);

    g_assert (sLabel == NULL);

    const gchar *sLabelGuide = app_indicator_get_label_guide (pIndicator);

    g_assert (sLabelGuide == NULL);

    app_indicator_set_label (pIndicator, NULL, NULL);
    sLabel = app_indicator_get_label (pIndicator);

    g_assert (sLabel == NULL);

    sLabelGuide = app_indicator_get_label_guide (pIndicator);

    g_assert (sLabelGuide == NULL);

    app_indicator_set_label (pIndicator, "", NULL);
    sLabel = app_indicator_get_label (pIndicator);

    g_assert (sLabel == NULL);

    sLabelGuide = app_indicator_get_label_guide (pIndicator);

    g_assert (sLabelGuide == NULL);

    app_indicator_set_label (pIndicator, NULL, "");
    sLabel = app_indicator_get_label (pIndicator);

    g_assert (sLabel == NULL);

    sLabelGuide = app_indicator_get_label_guide (pIndicator);

    g_assert (sLabelGuide == NULL);

    app_indicator_set_label (pIndicator, "", "");
    sLabel = app_indicator_get_label (pIndicator);

    g_assert (sLabel == NULL);

    sLabelGuide = app_indicator_get_label_guide (pIndicator);

    g_assert (sLabelGuide == NULL);

    app_indicator_set_label (pIndicator, "label", "");

    sLabel = app_indicator_get_label (pIndicator);
    gint nCompare = g_strcmp0 (sLabel, "label");

    g_assert (nCompare == 0);

    sLabelGuide = app_indicator_get_label_guide (pIndicator);

    g_assert (sLabelGuide == NULL);

    app_indicator_set_label (pIndicator, NULL, NULL);
    sLabel = app_indicator_get_label (pIndicator);

    g_assert (sLabel == NULL);

    sLabelGuide = app_indicator_get_label_guide (pIndicator);

    g_assert (sLabelGuide == NULL);

    app_indicator_set_label (pIndicator, "label", "guide");

    sLabel = app_indicator_get_label (pIndicator);
    nCompare = g_strcmp0 (sLabel, "label");

    g_assert (nCompare == 0);

    sLabelGuide = app_indicator_get_label_guide (pIndicator);
    nCompare = g_strcmp0 (sLabelGuide, "guide");

    g_assert (nCompare == 0);

    app_indicator_set_label (pIndicator, "label2", "guide");

    sLabel = app_indicator_get_label (pIndicator);
    nCompare = g_strcmp0 (sLabel, "label2");

    g_assert (nCompare == 0);

    sLabelGuide = app_indicator_get_label_guide (pIndicator);
    nCompare = g_strcmp0 (sLabelGuide, "guide");

    g_assert (nCompare == 0);

    app_indicator_set_label (pIndicator, "trick-label", "trick-guide");

    sLabel = app_indicator_get_label (pIndicator);
    nCompare = g_strcmp0 (sLabel, "trick-label");

    g_assert (nCompare == 0);

    sLabelGuide = app_indicator_get_label_guide (pIndicator);
    nCompare = g_strcmp0 (sLabelGuide, "trick-guide");

    g_assert (nCompare == 0);

    g_object_unref (G_OBJECT (pIndicator));
}

void onLabelSignals (AppIndicator *pIndicator G_GNUC_UNUSED, gchar *sLabel G_GNUC_UNUSED, gchar *sGuide G_GNUC_UNUSED, gpointer pData)
{
    gint *nCount = (gint*) pData;
    (*nCount)++;
}

void labelSignalsCheck (void)
{
    while (g_main_context_pending (NULL))
    {
        g_main_context_iteration (NULL, TRUE);
    }
}

void labelSignals (void)
{
    gint nLabelSignals = 0;
    AppIndicator *pIndicator = app_indicator_new ("my-id", "my-name", APP_INDICATOR_CATEGORY_APPLICATION_STATUS);

    g_assert (pIndicator != NULL);

    const gchar *sLabel = app_indicator_get_label (pIndicator);

    g_assert (sLabel == NULL);

    const gchar *sLabelGuide = app_indicator_get_label_guide (pIndicator);

    g_assert (sLabelGuide == NULL);

    g_signal_connect (G_OBJECT (pIndicator), "new-label", G_CALLBACK (onLabelSignals), &nLabelSignals);

    app_indicator_set_label (pIndicator, "label", "guide");

    g_assert (nLabelSignals == 0);

    labelSignalsCheck ();
    g_assert (nLabelSignals == 1);

    nLabelSignals = 0;
    app_indicator_set_label (pIndicator, "label", "guide");
    labelSignalsCheck ();

    g_assert (nLabelSignals == 0);

    app_indicator_set_label (pIndicator, "label2", "guide");
    labelSignalsCheck ();

    g_assert (nLabelSignals == 1);

    nLabelSignals = 0;
    app_indicator_set_label (pIndicator, "label1", "guide0");
    app_indicator_set_label (pIndicator, "label1", "guide1");
    app_indicator_set_label (pIndicator, "label2", "guide2");
    app_indicator_set_label (pIndicator, "label3", "guide3");
    labelSignalsCheck ();

    g_assert (nLabelSignals == 1);

    nLabelSignals = 0;
    app_indicator_set_label (pIndicator, NULL, NULL);
    labelSignalsCheck ();

    g_assert (nLabelSignals == 1);
}

void menuActions (void)
{
    AppIndicator *pIndicator = app_indicator_new ("my-id", "my-name", APP_INDICATOR_CATEGORY_APPLICATION_STATUS);

    g_assert (pIndicator != NULL);

    GParamSpec *pMenuProperty = g_object_class_find_property (G_OBJECT_GET_CLASS (pIndicator), "menu");
    GParamSpec *pActionsProperty = g_object_class_find_property (G_OBJECT_GET_CLASS (pIndicator), "actions");

    g_assert (pMenuProperty != NULL);
    g_assert (pActionsProperty != NULL);
    g_assert (G_PARAM_SPEC_VALUE_TYPE (pMenuProperty) == G_TYPE_MENU);
    g_assert (G_PARAM_SPEC_VALUE_TYPE (pActionsProperty) == G_TYPE_SIMPLE_ACTION_GROUP);

    GMenu *pMenu = g_menu_new ();
    GSimpleActionGroup *pActions = g_simple_action_group_new ();

    g_object_set (G_OBJECT (pIndicator), "menu", pMenu, "actions", pActions, NULL);

    GMenu *pRetrievedMenu = NULL;
    GSimpleActionGroup *pRetrievedActions = NULL;

    g_object_get (G_OBJECT (pIndicator), "menu", &pRetrievedMenu, "actions", &pRetrievedActions, NULL);

    g_assert (pRetrievedMenu == pMenu);
    g_assert (pRetrievedActions == pActions);

    g_object_unref (pRetrievedMenu);
    g_object_unref (pRetrievedActions);

    g_object_set (G_OBJECT (pIndicator), "menu", NULL, "actions", NULL, NULL);
    g_object_get (G_OBJECT (pIndicator), "menu", &pRetrievedMenu, "actions", &pRetrievedActions, NULL);

    g_assert (pRetrievedMenu == NULL);
    g_assert (pRetrievedActions == NULL);

    g_object_unref (pMenu);
    g_object_unref (pActions);
    g_object_unref (pIndicator);
}

gint main (gint argc, gchar * argv[])
{
    g_test_init (&argc, &argv, NULL);

    g_test_add_func ("/indicator-application/libappindicator/init", init);
    g_test_add_func ("/indicator-application/libappindicator/init_props", initProps);
    g_test_add_func ("/indicator-application/libappindicator/init_set_props", initSetProps);
    g_test_add_func ("/indicator-application/libappindicator/prop_signals", propSignals);
    g_test_add_func ("/indicator-application/libappindicator/set_label", setLabel);
    g_test_add_func ("/indicator-application/libappindicator/label_signals", labelSignals);
    g_test_add_func ("/indicator-application/libappindicator/menu_actions", menuActions);

    return g_test_run ();
}

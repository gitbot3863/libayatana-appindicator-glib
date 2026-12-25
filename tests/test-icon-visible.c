#include <ayatana-appindicator.h>

static guint m_nIconSignals = 0;
static guint m_nAttentionSignals = 0;

static void onNewIcon (AppIndicator *pIndicator G_GNUC_UNUSED)
{
    m_nIconSignals++;
}

static void onNewAttentionIcon (AppIndicator *pIndicator G_GNUC_UNUSED)
{
    m_nAttentionSignals++;
}

static void iconVisible (void)
{
    AppIndicator *pIndicator = app_indicator_new ("icon-visible-test", "indicator-messages", APP_INDICATOR_CATEGORY_APPLICATION_STATUS);
    g_assert_nonnull (pIndicator);

    GParamSpec *pProperty = g_object_class_find_property (G_OBJECT_GET_CLASS (pIndicator), "icon-visible");
    g_assert_nonnull (pProperty);
    g_assert_cmpuint (G_PARAM_SPEC_VALUE_TYPE (pProperty), ==, G_TYPE_BOOLEAN);

    gboolean bVisible = FALSE;
    g_object_get (pIndicator, "icon-visible", &bVisible, NULL);
    g_assert_true (bVisible);
    bVisible = app_indicator_get_icon_visible (pIndicator);
    g_assert_true (bVisible);

    g_object_set (pIndicator, "icon-visible", FALSE, NULL);
    bVisible = app_indicator_get_icon_visible (pIndicator);
    g_assert_true (bVisible);

    m_nIconSignals = 0;
    m_nAttentionSignals = 0;
    g_signal_connect (pIndicator, "new-icon", G_CALLBACK (onNewIcon), NULL);
    g_signal_connect (pIndicator, "new-attention-icon", G_CALLBACK (onNewAttentionIcon), NULL);

    gboolean bResult = app_indicator_set_icon_visible (pIndicator, FALSE);
    g_assert_true (bResult);
    bVisible = app_indicator_get_icon_visible (pIndicator);
    g_assert_true (bVisible);
    g_assert_cmpuint (m_nIconSignals, ==, 0);
    g_assert_cmpuint (m_nAttentionSignals, ==, 0);

    const gchar *sEffectiveLabel = app_indicator_set_label (pIndicator, "Ready", "Working");
    g_assert_cmpstr (sEffectiveLabel, ==, "Ready");
    const gchar* sGuide = app_indicator_get_label_guide (pIndicator);
    g_assert_cmpstr (sGuide, ==, "Working");

    bResult = app_indicator_set_icon_visible (pIndicator, FALSE);
    g_assert_false (bResult);
    bVisible = app_indicator_get_icon_visible (pIndicator);
    g_assert_false (bVisible);
    g_object_get (pIndicator, "icon-visible", &bVisible, NULL);
    g_assert_false (bVisible);
    g_assert_cmpuint (m_nIconSignals, ==, 1);
    g_assert_cmpuint (m_nAttentionSignals, ==, 1);

    const gchar *sOldLabel = app_indicator_get_label (pIndicator);
    sEffectiveLabel = app_indicator_set_label (pIndicator, NULL, NULL);
    g_assert_true (sEffectiveLabel == sOldLabel);
    const gchar* sLabel = app_indicator_get_label (pIndicator);
    g_assert_cmpstr (sLabel, ==, "Ready");
    sGuide = app_indicator_get_label_guide (pIndicator);
    g_assert_cmpstr (sGuide, ==, "Working");

    sEffectiveLabel = app_indicator_set_label (pIndicator, "   \t", "Changed");
    g_assert_true (sEffectiveLabel == sOldLabel);
    sLabel = app_indicator_get_label (pIndicator);
    g_assert_cmpstr (sLabel, ==, "Ready");
    sGuide = app_indicator_get_label_guide (pIndicator);
    g_assert_cmpstr (sGuide, ==, "Working");

    g_object_set (pIndicator, "label", "", NULL);
    sLabel = app_indicator_get_label (pIndicator);
    g_assert_cmpstr (sLabel, ==, "Ready");

    g_object_set (pIndicator, "icon-visible", TRUE, NULL);
    bVisible = app_indicator_get_icon_visible (pIndicator);
    g_assert_true (bVisible);
    g_assert_cmpuint (m_nIconSignals, ==, 2);
    g_assert_cmpuint (m_nAttentionSignals, ==, 2);

    sEffectiveLabel = app_indicator_set_label (pIndicator, NULL, NULL);
    g_assert_null (sEffectiveLabel);
    sLabel = app_indicator_get_label (pIndicator);
    g_assert_null (sLabel);
    sGuide = app_indicator_get_label_guide (pIndicator);
    g_assert_null (sGuide);

    const gchar *sIcon = app_indicator_get_icon (pIndicator);
    g_assert_cmpstr (sIcon, ==, "indicator-messages");

    g_object_unref (pIndicator);
}

gint main (gint argc, gchar *argv[])
{
    g_test_init (&argc, &argv, NULL);
    g_test_add_func ("/app-indicator/icon-visible", iconVisible);

    return g_test_run ();
}

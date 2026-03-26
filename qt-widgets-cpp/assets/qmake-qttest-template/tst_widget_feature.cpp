#include <QtTest>
#include <QSignalSpy>

#include "{{HEADER_UNDER_TEST}}"

class Test{{CLASS_UNDER_TEST}} : public QObject
{
    Q_OBJECT

public:
    Test{{CLASS_UNDER_TEST}}()
    {
    }

private slots:
    void initTestCase();
    void cleanupTestCase();
    void should_create_default_state();
    void should_emit_expected_signal();
};

void Test{{CLASS_UNDER_TEST}}::initTestCase()
{
}

void Test{{CLASS_UNDER_TEST}}::cleanupTestCase()
{
}

void Test{{CLASS_UNDER_TEST}}::should_create_default_state()
{
    {{CLASS_UNDER_TEST}} widget;

    QVERIFY(true);
}

void Test{{CLASS_UNDER_TEST}}::should_emit_expected_signal()
{
    {{CLASS_UNDER_TEST}} widget;

    QSignalSpy spy(&widget, SIGNAL(destroyed(QObject*)));
    QVERIFY(spy.isValid());
}

QTEST_MAIN(Test{{CLASS_UNDER_TEST}})
#include "tst_widget_feature.moc"

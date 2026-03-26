#include <QtTest>
#include <QDialog>
#include <QMainWindow>
#include <QPointer>
#include <QSignalSpy>

class SampleDialog : public QDialog
{
    Q_OBJECT

public:
    SampleDialog(QWidget *parent = 0)
    {
        if (parent) {
            setParent(parent);
        }
    }
};

class SampleMainWindow : public QMainWindow
{
    Q_OBJECT

public:
    SampleMainWindow(QWidget *parent = 0)
    {
        if (parent) {
            setParent(parent);
        }
    }
};

class TestWindowCloseBehavior : public QObject
{
    Q_OBJECT

public:
    TestWindowCloseBehavior()
    {
    }

private slots:
    void should_set_result_when_dialog_accepts();
    void should_set_result_when_dialog_rejects();
    void should_hide_dialog_after_close();
    void should_destroy_dialog_when_delete_on_close_enabled();
    void should_close_main_window();
};

void TestWindowCloseBehavior::should_set_result_when_dialog_accepts()
{
    SampleDialog dialog;

    QCOMPARE(dialog.result(), 0);

    dialog.accept();

    QCOMPARE(dialog.result(), static_cast<int>(QDialog::Accepted));
}

void TestWindowCloseBehavior::should_set_result_when_dialog_rejects()
{
    SampleDialog dialog;

    dialog.reject();

    QCOMPARE(dialog.result(), static_cast<int>(QDialog::Rejected));
}

void TestWindowCloseBehavior::should_hide_dialog_after_close()
{
    SampleDialog dialog;

    dialog.show();
    QVERIFY(QTest::qWaitForWindowExposed(&dialog));

    QVERIFY(dialog.isVisible());

    dialog.close();

    QTRY_VERIFY(!dialog.isVisible());
}

void TestWindowCloseBehavior::should_destroy_dialog_when_delete_on_close_enabled()
{
    QPointer<SampleDialog> dialog = new SampleDialog();
    QSignalSpy spy(dialog.data(), &QObject::destroyed);

    QVERIFY(spy.isValid());

    dialog->setAttribute(Qt::WA_DeleteOnClose, true);
    dialog->show();
    QVERIFY(QTest::qWaitForWindowExposed(dialog.data()));

    dialog->close();

    QTRY_VERIFY(dialog.isNull());
    QCOMPARE(spy.count(), 1);
}

void TestWindowCloseBehavior::should_close_main_window()
{
    SampleMainWindow window;

    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));

    QVERIFY(window.isVisible());

    window.close();

    QTRY_VERIFY(!window.isVisible());
}

QTEST_MAIN(TestWindowCloseBehavior)
#include "tst_window_close_behavior.moc"

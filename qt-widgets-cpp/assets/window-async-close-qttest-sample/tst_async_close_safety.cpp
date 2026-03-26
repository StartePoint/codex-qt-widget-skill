#include <QtTest>
#include <QCloseEvent>
#include <QDialog>
#include <QPointer>
#include <QTimer>

class AsyncCloseSafeDialog : public QDialog
{
    Q_OBJECT

public:
    AsyncCloseSafeDialog(QWidget *parent = 0)
    {
        if (parent) {
            setParent(parent);
        }

        m_timer = new QTimer(this);
        m_timer->setSingleShot(true);
        connect(m_timer, &QTimer::timeout, this, &AsyncCloseSafeDialog::handleTimeout);
    }

    void scheduleWork(int intervalMs)
    {
        m_timeoutHandled = false;
        m_timer->start(intervalMs);
    }

    bool timeoutHandled() const
    {
        return m_timeoutHandled;
    }

protected:
    void closeEvent(QCloseEvent *event) override
    {
        if (m_timer->isActive()) {
            m_timer->stop();
        }

        QDialog::closeEvent(event);
    }

private slots:
    void handleTimeout()
    {
        if (!isVisible()) {
            return;
        }

        m_timeoutHandled = true;
    }

private:
    QTimer *m_timer = 0;
    bool m_timeoutHandled = false;
};

class TestAsyncCloseSafety : public QObject
{
    Q_OBJECT

public:
    TestAsyncCloseSafety()
    {
    }

private slots:
    void should_stop_timer_on_close();
    void should_be_destroyed_safely_after_delete_later();
};

void TestAsyncCloseSafety::should_stop_timer_on_close()
{
    AsyncCloseSafeDialog dialog;

    dialog.show();
    QVERIFY(QTest::qWaitForWindowExposed(&dialog));

    dialog.scheduleWork(50);
    dialog.close();

    QTRY_VERIFY(!dialog.isVisible());
    QTest::qWait(80);
    QVERIFY(!dialog.timeoutHandled());
}

void TestAsyncCloseSafety::should_be_destroyed_safely_after_delete_later()
{
    QPointer<AsyncCloseSafeDialog> dialog = new AsyncCloseSafeDialog();

    dialog->show();
    QVERIFY(QTest::qWaitForWindowExposed(dialog.data()));

    dialog->scheduleWork(20);
    dialog->deleteLater();

    QTRY_VERIFY(dialog.isNull());
}

QTEST_MAIN(TestAsyncCloseSafety)
#include "tst_async_close_safety.moc"

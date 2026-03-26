#include <QtTest>
#include <QAbstractTableModel>
#include <QSignalSpy>
#include <QTableView>

class SampleTableModel : public QAbstractTableModel
{
    Q_OBJECT

public:
    SampleTableModel(QObject *parent = 0)
    {
        if (parent) {
            setParent(parent);
        }

        m_rows.append(QStringList() << QStringLiteral("A1") << QStringLiteral("B1"));
        m_rows.append(QStringList() << QStringLiteral("A2") << QStringLiteral("B2"));
    }

    int rowCount(const QModelIndex &parent = QModelIndex()) const override
    {
        if (parent.isValid()) {
            return 0;
        }

        return m_rows.count();
    }

    int columnCount(const QModelIndex &parent = QModelIndex()) const override
    {
        if (parent.isValid()) {
            return 0;
        }

        return 2;
    }

    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override
    {
        if (!index.isValid() || role != Qt::DisplayRole) {
            return QVariant();
        }

        return m_rows.at(index.row()).at(index.column());
    }

    void resetData()
    {
        beginResetModel();
        m_rows.clear();
        m_rows.append(QStringList() << QStringLiteral("C1") << QStringLiteral("D1"));
        endResetModel();
    }

private:
    QList<QStringList> m_rows;
};

class TestModelViewFeature : public QObject
{
    Q_OBJECT

public:
    TestModelViewFeature()
    {
    }

private slots:
    void should_report_expected_dimensions();
    void should_return_expected_display_data();
    void should_bind_model_to_table_view();
    void should_emit_model_reset_when_data_changes();
};

void TestModelViewFeature::should_report_expected_dimensions()
{
    SampleTableModel model;

    QCOMPARE(model.rowCount(), 2);
    QCOMPARE(model.columnCount(), 2);
}

void TestModelViewFeature::should_return_expected_display_data()
{
    SampleTableModel model;

    QCOMPARE(model.data(model.index(0, 0), Qt::DisplayRole).toString(), QStringLiteral("A1"));
    QCOMPARE(model.data(model.index(1, 1), Qt::DisplayRole).toString(), QStringLiteral("B2"));
}

void TestModelViewFeature::should_bind_model_to_table_view()
{
    SampleTableModel model;
    QTableView view;

    view.setModel(&model);

    QCOMPARE(view.model(), &model);
    QVERIFY(view.model()->index(0, 0).isValid());
}

void TestModelViewFeature::should_emit_model_reset_when_data_changes()
{
    SampleTableModel model;
    QSignalSpy spy(&model, &QAbstractItemModel::modelReset);

    QVERIFY(spy.isValid());

    model.resetData();

    QCOMPARE(spy.count(), 1);
    QCOMPARE(model.data(model.index(0, 0), Qt::DisplayRole).toString(), QStringLiteral("C1"));
}

QTEST_MAIN(TestModelViewFeature)
#include "tst_model_view_feature.moc"

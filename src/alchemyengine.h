#ifndef ALCHEMYENGINE_H
#define ALCHEMYENGINE_H

#include <QObject>
#include <QString>
#include <QTimer>
#include <QColor>
#include <QMap>
#include <QPair>
#include <QStringList>

class AlchemyEngine : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString currentOrderText READ currentOrderText NOTIFY orderChanged)
    Q_PROPERTY(QString potionStateName READ potionStateName NOTIFY cauldronChanged)
    Q_PROPERTY(QColor liquidColor READ liquidColor NOTIFY cauldronChanged)
    Q_PROPERTY(int temperature READ temperature NOTIFY cauldronChanged)
    Q_PROPERTY(int toxicity READ toxicity NOTIFY cauldronChanged)
    Q_PROPERTY(int brewProgress READ brewProgress NOTIFY cauldronChanged)
    Q_PROPERTY(int score READ score NOTIFY scoreChanged)
    Q_PROPERTY(QString statusMessage READ statusMessage NOTIFY statusChanged)

public:
    explicit AlchemyEngine(QObject *parent = nullptr);

    QString currentOrderText() const { return m_currentOrderText; }
    QString potionStateName() const { return m_potionStateName; }
    QColor liquidColor() const { return m_liquidColor; }
    int temperature() const { return m_temperature; }
    int toxicity() const { return m_toxicity; }
    int brewProgress() const { return m_brewProgress; }
    int score() const { return m_score; }
    QString statusMessage() const { return m_statusMessage; }

    Q_INVOKABLE void addIngredient(const QString &ingredientId);
    Q_INVOKABLE void toggleHeat();
    Q_INVOKABLE void servePotion();
    Q_INVOKABLE void clearCauldron();

signals:
    void orderChanged();
    void cauldronChanged();
    void scoreChanged();
    void statusChanged();

private slots:
    void onTimerTick();

private:
    void generateNewOrder();
    void evaluateRecipeGraph();

    QTimer *m_timer;
    bool m_isHeating = false;

    QStringList m_addedIngredients;
    QString m_currentPotionId = "water";
    QString m_potionStateName = "Чистая вода";
    QColor m_liquidColor = QColor("#3498db");
    int m_temperature = 25;
    int m_toxicity = 0;
    int m_brewProgress = 0;

    QString m_targetPotionId;
    int m_maxAllowedToxicity = 20;
    QString m_currentOrderText;

    int m_score = 0;
    QString m_statusMessage = "Добавьте ингредиенты и включите огонь";

    QMap<QPair<QString, QString>, QString> m_recipeGraph;
};

#endif // ALCHEMYENGINE_H

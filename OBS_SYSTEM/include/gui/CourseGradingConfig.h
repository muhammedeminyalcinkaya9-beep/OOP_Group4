#ifndef COURSEGRADINGCONFIG_H
#define COURSEGRADINGCONFIG_H

#include <QList>
#include <QMap>
#include <QString>
#include <QStringList>

namespace CourseGradingConfig {

struct GradeComponent {
    QString key;    // "midterm", "quiz", "lab", "homework", "project", "final"
    QString label;  // "Midterm", "Quiz", "Lab", "Homework", "Project", "Final"
    double weight;  // 0.0 - 1.0 (total 1.0)
};

inline QList<GradeComponent> componentsForCourse(const QString& courseCode) {
    const QString code = courseCode.trimmed().toUpper();

    // Object Oriented Programming: 25% Midterm + 20% Quiz & Homework (10% + 10%) + 25% Project + 30% Final
    if (code == "CENG201") {
        return {
            {QStringLiteral("midterm"), QStringLiteral("Midterm"), 0.25},
            {QStringLiteral("quiz"), QStringLiteral("Quiz"), 0.10},
            {QStringLiteral("homework"), QStringLiteral("Homework"), 0.10},
            {QStringLiteral("project"), QStringLiteral("Project"), 0.25},
            {QStringLiteral("final"), QStringLiteral("Final"), 0.30}
        };
    }

    // Laboratory + Quiz + Midterm + Final
    if (code == "CENG113" || code == "CENG114" ||
        code == "CENG202" || code == "CENG203" || code == "CENG209" ||
        code == "CENG301" || code == "CENG305" || code == "PHYS101" ||
        code == "PHYS102" || code == "CHEM101") {
        return {
            {QStringLiteral("midterm"), QStringLiteral("Midterm"), 0.30},
            {QStringLiteral("quiz"), QStringLiteral("Quiz"), 0.10},
            {QStringLiteral("lab"), QStringLiteral("Lab"), 0.15},
            {QStringLiteral("final"), QStringLiteral("Final"), 0.45}
        };
    }

    // Project / Homework-oriented courses: Midterm + Homework + Project + Final
    if (code == "CENG315" || code == "CENG316" || code == "CENG415" ||
        code == "CENG462" || code == "CENG306" || code == "CENG401" ||
        code == "CENG402" || code == "CENG431" || code == "MCE401" ||
        code == "MCE402" || code == "IE491" || code == "IE492" ||
        code == "AEE411" || code == "AEE412") {
        return {
            {QStringLiteral("midterm"), QStringLiteral("Midterm"), 0.25},
            {QStringLiteral("homework"), QStringLiteral("Homework"), 0.15},
            {QStringLiteral("project"), QStringLiteral("Project"), 0.25},
            {QStringLiteral("final"), QStringLiteral("Final"), 0.35}
        };
    }

    // Deterministic component distribution by course code for remaining courses
    unsigned int hash = 0;
    for (const QChar ch : code)
        hash = hash * 31u + ch.unicode();

    switch (hash % 6) {
    case 0: // Midterm + Final only
        return {
            {QStringLiteral("midterm"), QStringLiteral("Midterm"), 0.40},
            {QStringLiteral("final"), QStringLiteral("Final"), 0.60}
        };
    case 1: // Midterm + Quiz + Final
        return {
            {QStringLiteral("midterm"), QStringLiteral("Midterm"), 0.35},
            {QStringLiteral("quiz"), QStringLiteral("Quiz"), 0.15},
            {QStringLiteral("final"), QStringLiteral("Final"), 0.50}
        };
    case 2: // Midterm + Homework + Final
        return {
            {QStringLiteral("midterm"), QStringLiteral("Midterm"), 0.35},
            {QStringLiteral("homework"), QStringLiteral("Homework"), 0.15},
            {QStringLiteral("final"), QStringLiteral("Final"), 0.50}
        };
    case 3: // Midterm + Lab + Final
        return {
            {QStringLiteral("midterm"), QStringLiteral("Midterm"), 0.30},
            {QStringLiteral("lab"), QStringLiteral("Lab"), 0.20},
            {QStringLiteral("final"), QStringLiteral("Final"), 0.50}
        };
    case 4: // Midterm + Quiz + Homework + Final
        return {
            {QStringLiteral("midterm"), QStringLiteral("Midterm"), 0.30},
            {QStringLiteral("quiz"), QStringLiteral("Quiz"), 0.10},
            {QStringLiteral("homework"), QStringLiteral("Homework"), 0.15},
            {QStringLiteral("final"), QStringLiteral("Final"), 0.45}
        };
    default: // Midterm + Lab + Homework + Final
        return {
            {QStringLiteral("midterm"), QStringLiteral("Midterm"), 0.30},
            {QStringLiteral("lab"), QStringLiteral("Lab"), 0.15},
            {QStringLiteral("homework"), QStringLiteral("Homework"), 0.15},
            {QStringLiteral("final"), QStringLiteral("Final"), 0.40}
        };
    }
}

inline bool hasComponent(const QString& courseCode, const QString& componentKey) {
    const QList<GradeComponent> comps = componentsForCourse(courseCode);
    for (const GradeComponent& c : comps) {
        if (c.key == componentKey)
            return true;
    }
    return false;
}

inline QString componentSummary(const QString& courseCode) {
    const QList<GradeComponent> comps = componentsForCourse(courseCode);
    QStringList parts;
    for (const GradeComponent& c : comps) {
        parts.append(c.label + QStringLiteral(" %") +
                     QString::number(qRound(c.weight * 100.0)));
    }
    return parts.join(QStringLiteral(" + "));
}

inline double calculateWeightedAverage(const QString& courseCode,
                                       const QMap<QString, QString>& scores,
                                       bool finalVisible,
                                       bool& allComponentsPresent) {
    allComponentsPresent = false;
    if (!finalVisible)
        return -1.0;

    const QList<GradeComponent> comps = componentsForCourse(courseCode);
    double total = 0.0;
    for (const GradeComponent& c : comps) {
        bool ok = false;
        const double val = scores.value(c.key).toDouble(&ok);
        if (!ok)
            return -1.0;
        total += val * c.weight;
    }
    allComponentsPresent = true;
    return total;
}

} // namespace CourseGradingConfig

#endif // COURSEGRADINGCONFIG_H

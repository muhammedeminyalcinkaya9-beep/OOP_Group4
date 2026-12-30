# Qt Palette & StyleSheet Renk Ekleme Rehberi

Bu rehber hem **Qt Designer (Palette & StyleSheet)** üzerinden hem de **C++ (`QPalette`)** koduyla widget/buton renklerini nasıl değiştirebileceğini gösterir.

---

## 1. Önemli Not: `palette` mi `styleSheet` mi?

Qt'de bir widget veya üst penceresinde **`styleSheet`** tanımlıysa (örneğin `OBS_SYSTEM/ui/StudentDashboard.ui` ve `AcademicianDashboard.ui` içinde üst seviyede `QPushButton { background-color: ... }` tanımlıdır), **`styleSheet` her zaman `palette` ayarını ezer (override eder).**

* Eğer widget'ta `styleSheet` **yoksa**: Qt Designer'da `palette -> Change Palette...` veya C++'ta `QPalette` doğrudan çalışır (`autoFillBackground` kutucuğunu işaretlemeyi unutma).
* Eğer widget'ta veya ana pencerede `styleSheet` **varsa**: Qt Designer'da butona sağ tıklayıp **`Change styleSheet...` -> `Add Color ▾`** kısmından renk eklemek en garantili yöntemdir.

---

## 2. Qt Designer `palette` Kısmındaki Renk Rolleri (`ColorRole`)

Qt Designer sağ panelde **`QWidget` -> `palette` -> `Change Palette...`** penceresini açtığında karşılıklı roller şunlardır:

| Qt Palette Rolü (`QPalette::ColorRole`) | Ne İşe Yarar? |
| :--- | :--- |
| **`Window`** | Pencere, `QFrame` veya `QWidget` genel arka plan rengi (`autoFillBackground = true` olmalı) |
| **`WindowText`** | `QLabel` ve genel pencere üstündeki yazı rengi |
| **`Button`** | `QPushButton` arka plan rengi |
| **`ButtonText`** | `QPushButton` üzerindeki yazı rengi |
| **`Base`** | `QLineEdit`, `QTableWidget`, `QTextEdit`, `QComboBox` iç arka plan rengi |
| **`AlternateBase`** | Tablolarda (`alternatingRowColors` açıkken) çift satır arka plan rengi |
| **`Text`** | `QLineEdit` ve tablo hücrelerinin içindeki yazı rengi |
| **`PlaceholderText`** | `QLineEdit` boşken görünen ipucu (`placeholder`) yazı rengi |
| **`Highlight`** | Tabloda veya metinde seçili satırın/öğenin arka plan rengi |
| **`HighlightedText`** | Seçili satırın/öğenin yazı rengi |

**Qt Designer'da Kodu Yapıştırma:**
Rolün yanındaki renk kutusuna çift tıkla -> Açılan pencerede sağ alttaki **`HTML:`** kutusuna `#2563EB` gibi HEX kodunu yapıştır veya `Red / Green / Blue` kutularına RGB sayılarını gir.

---

## 3. C++ Kodunda `QPalette` ile Renk Ekleme Kodları

```cpp
#include <QPalette>
#include <QColor>

// 1) Buton rengi değiştirme (HEX kodu ile)
QPalette btnPal = ui->myButton->palette();
btnPal.setColor(QPalette::Button, QColor("#2563EB"));      // Buton arka planı
btnPal.setColor(QPalette::ButtonText, QColor("#FFFFFF"));  // Buton yazısı
ui->myButton->setAutoFillBackground(true);
ui->myButton->setPalette(btnPal);
ui->myButton->update();

// 2) Panel / Frame arka planı ve Label yazı rengi değiştirme (RGB ile)
QPalette framePal = ui->myFrame->palette();
framePal.setColor(QPalette::Window, QColor(24, 24, 27));        // #18181B
framePal.setColor(QPalette::WindowText, QColor(251, 191, 36));  // #FBBF24
ui->myFrame->setAutoFillBackground(true);
ui->myFrame->setPalette(framePal);

// 3) Input / Tablo (QLineEdit, QTableWidget) renklerini değiştirme
QPalette inputPal = ui->myLineEdit->palette();
inputPal.setColor(QPalette::Base, QColor("#F8FAFC"));             // İç arka plan
inputPal.setColor(QPalette::Text, QColor("#0F172A"));             // Yazı rengi
inputPal.setColor(QPalette::PlaceholderText, QColor("#64748B"));  // İpucu yazısı
inputPal.setColor(QPalette::Highlight, QColor("#2563EB"));        // Seçim rengi
inputPal.setColor(QPalette::HighlightedText, QColor("#FFFFFF"));  // Seçili yazı
ui->myLineEdit->setPalette(inputPal);

// 4) Duruma göre (Active / Disabled) Palette rengi verme
btnPal.setColor(QPalette::Active, QPalette::Button, QColor("#16A34A"));
btnPal.setColor(QPalette::Disabled, QPalette::Button, QColor("#CBD5E1"));
btnPal.setColor(QPalette::Disabled, QPalette::ButtonText, QColor("#64748B"));
ui->myButton->setPalette(btnPal);
```

---

## 4. Qt Designer `styleSheet` (`Add Color`) Kodları

Qt Designer'da bir butona sağ tıklayıp **`Change styleSheet...`** dediğinde `Add Color ▾` menüsünün eklediği özellikler ve hazır buton şablonu:

```css
/* Temel Renk Özellikleri */
background-color: #2563EB;           /* Arka plan rengi */
color: #FFFFFF;                      /* Yazı rengi */
border: 1px solid #1D4ED8;           /* Kenarlık rengi */
selection-background-color: #2563EB; /* Seçili arka plan */
selection-color: #FFFFFF;            /* Seçili yazı rengi */
alternate-background-color: #F1F5F9; /* Tablo alternatif satır rengi */
```

### Projedeki Butonlar İçin Hazır Kopyala-Yapıştır Şablonu:
```css
QPushButton {
    background-color: #2563EB;
    color: #FFFFFF;
    border: none;
    border-radius: 6px;
    padding: 6px 12px;
    font-weight: bold;
}

QPushButton:hover {
    background-color: #1D4ED8;
}

QPushButton:pressed, QPushButton:checked {
    background-color: #1E40AF;
    color: #FFFFFF;
}

QPushButton:disabled {
    background-color: #CBD5E1;
    color: #64748B;
}
```

---

## 5. `QWidget` ve `QFrame` Arka Plan Rengi Değiştirme (`HomeScreen.ui` Örneği)

Buton dışındaki arka planı veya kartı boyamak için `QPushButton { ... }` **değil**, ilgili widget'ın sınıfı ve nesne adıyla (`QWidget#...` veya `QFrame#...`) yazılmalıdır.

### 1) Tüm Ekranın En Arka Planı (`HomeScreen` — `QWidget`)
```css
QWidget#HomeScreen {
    background-color: #f1f3f6;
}
```

### 2) Butonların Arkasındaki Kart (`roleCard` — `QFrame`)
```css
QFrame#roleCard {
    background-color: #0284C7;
    border: 1px solid #0369A1;
    border-radius: 16px;
}
```
*(HEX kodlarını [2_15_Adet_Hazir_Renk_Paleti.md](2_15_Adet_Hazir_Renk_Paleti.md) dosyasındaki renklerle değiştirebilirsin.)*


# 15 Adet Hazır Qt UI Renk Kodu (Buton, Kart ve Arka Plan İçin)

Aşağıdaki 15 rengin her biri için doğrudan Qt Designer **`Change styleSheet...`** içine yapıştırabileceğin kodlar alt alta ayrılmıştır:
* **Buton (`QPushButton`)**
* **Kart / Panel (`QFrame#roleCard`)**
* **Ekran Arka Planı (`QWidget#HomeScreen`)**

---

## 15 Renk Özet Tablosu

| # | Renk Adı / Kullanım Yeri | Ana HEX | RGB Kodu | Hover / Kenarlık HEX | Uygun Yazı HEX |
| :-: | :--- | :---: | :---: | :---: | :---: |
| **1** | **Royal Blue** (Ana İşlem / Kaydet) | `#2563EB` | `37, 99, 235` | `#1D4ED8` | `#FFFFFF` |
| **2** | **Navy Slate** (Kurumsal Lacivert - OBS) | `#263B60` | `38, 59, 96` | `#1D2E4B` | `#FFFFFF` |
| **3** | **Sky Cyan** (Bilgi / Güncelle / Detay) | `#0284C7` | `2, 132, 199` | `#0369A1` | `#FFFFFF` |
| **4** | **Teal Mint** (Petrol Yeşili / Sekme) | `#0D9488` | `13, 148, 136` | `#0F766E` | `#FFFFFF` |
| **5** | **Emerald Green** (Onayla / Başarılı) | `#16A34A` | `22, 163, 74` | `#15803D` | `#FFFFFF` |
| **6** | **Indigo Violet** (Modern Mor-Mavi) | `#4F46E5` | `79, 70, 229` | `#4338CA` | `#FFFFFF` |
| **7** | **Royal Purple** (Özel İşlem / Simülasyon) | `#7C3AED` | `124, 58, 237` | `#6D28D9` | `#FFFFFF` |
| **8** | **Crimson Red** (Sil / Reddet / Çıkış) | `#DC2626` | `220, 38, 38` | `#B91C1C` | `#FFFFFF` |
| **9** | **Rose Crimson** (Bordo / Vurgu) | `#E11D48` | `225, 29, 72` | `#BE123C` | `#FFFFFF` |
| **10** | **Amber Gold** (Sarı-Kehribar / Uyarı) | `#D97706` | `217, 119, 6` | `#B45309` | `#FFFFFF` |
| **11** | **Warm Bronze & Gold** (Koyu Menü Başlığı) | `#423828` | `66, 56, 40` | `#524632` | `#FBBF24` |
| **12** | **Sunset Orange** (Canlı Turuncu) | `#EA580C` | `234, 88, 12` | `#C2410C` | `#FFFFFF` |
| **13** | **Charcoal Dark** (Koyu Sidebar / Menü) | `#18181B` | `24, 24, 27` | `#27272A` | `#E4E4E7` |
| **14** | **Slate Gray** (İkincil / Geri Dön / İptal) | `#475569` | `71, 85, 105` | `#334155` | `#FFFFFF` |
| **15** | **Soft Ice Surface** (Açık Kart / Panel) | `#F1F5F9` | `241, 245, 249` | `#CBD5E1` | `#0F172A` |

---

## Her Renk İçin Hazır Yapıştırma Kodları

### 1. Royal Blue (`#2563EB`)
**Buton (`QPushButton`):**
```css
QPushButton { background-color: #2563EB; color: #FFFFFF; border-radius: 6px; padding: 6px 12px; font-weight: bold; }
QPushButton:hover { background-color: #1D4ED8; }
```
**Kart (`QFrame#roleCard`):**
```css
QFrame#roleCard { background-color: #2563EB; border: 1px solid #1D4ED8; border-radius: 16px; }
```
**Ekran Arka Planı (`QWidget#HomeScreen`):**
```css
QWidget#HomeScreen { background-color: #2563EB; }
```

---

### 2. Navy Slate (`#263B60`)
**Buton (`QPushButton`):**
```css
QPushButton { background-color: #263B60; color: #FFFFFF; border-radius: 6px; padding: 6px 12px; font-weight: bold; }
QPushButton:hover { background-color: #1D2E4B; }
```
**Kart (`QFrame#roleCard`):**
```css
QFrame#roleCard { background-color: #263B60; border: 1px solid #1D2E4B; border-radius: 16px; }
```
**Ekran Arka Planı (`QWidget#HomeScreen`):**
```css
QWidget#HomeScreen { background-color: #263B60; }
```

---

### 3. Sky Cyan (`#0284C7`)
**Buton (`QPushButton`):**
```css
QPushButton { background-color: #0284C7; color: #FFFFFF; border-radius: 6px; padding: 6px 12px; font-weight: bold; }
QPushButton:hover { background-color: #0369A1; }
```
**Kart (`QFrame#roleCard`):**
```css
QFrame#roleCard { background-color: #0284C7; border: 1px solid #0369A1; border-radius: 16px; }
```
**Ekran Arka Planı (`QWidget#HomeScreen`):**
```css
QWidget#HomeScreen { background-color: #0284C7; }
```

---

### 4. Teal Mint (`#0D9488`)
**Buton (`QPushButton`):**
```css
QPushButton { background-color: #0D9488; color: #FFFFFF; border-radius: 6px; padding: 6px 12px; font-weight: bold; }
QPushButton:hover { background-color: #0F766E; }
```
**Kart (`QFrame#roleCard`):**
```css
QFrame#roleCard { background-color: #0D9488; border: 1px solid #0F766E; border-radius: 16px; }
```
**Ekran Arka Planı (`QWidget#HomeScreen`):**
```css
QWidget#HomeScreen { background-color: #0D9488; }
```

---

### 5. Emerald Green (`#16A34A`)
**Buton (`QPushButton`):**
```css
QPushButton { background-color: #16A34A; color: #FFFFFF; border-radius: 6px; padding: 6px 12px; font-weight: bold; }
QPushButton:hover { background-color: #15803D; }
```
**Kart (`QFrame#roleCard`):**
```css
QFrame#roleCard { background-color: #16A34A; border: 1px solid #15803D; border-radius: 16px; }
```
**Ekran Arka Planı (`QWidget#HomeScreen`):**
```css
QWidget#HomeScreen { background-color: #16A34A; }
```

---

### 6. Indigo Violet (`#4F46E5`)
**Buton (`QPushButton`):**
```css
QPushButton { background-color: #4F46E5; color: #FFFFFF; border-radius: 6px; padding: 6px 12px; font-weight: bold; }
QPushButton:hover { background-color: #4338CA; }
```
**Kart (`QFrame#roleCard`):**
```css
QFrame#roleCard { background-color: #4F46E5; border: 1px solid #4338CA; border-radius: 16px; }
```
**Ekran Arka Planı (`QWidget#HomeScreen`):**
```css
QWidget#HomeScreen { background-color: #4F46E5; }
```

---

### 7. Royal Purple (`#7C3AED`)
**Buton (`QPushButton`):**
```css
QPushButton { background-color: #7C3AED; color: #FFFFFF; border-radius: 6px; padding: 6px 12px; font-weight: bold; }
QPushButton:hover { background-color: #6D28D9; }
```
**Kart (`QFrame#roleCard`):**
```css
QFrame#roleCard { background-color: #7C3AED; border: 1px solid #6D28D9; border-radius: 16px; }
```
**Ekran Arka Planı (`QWidget#HomeScreen`):**
```css
QWidget#HomeScreen { background-color: #7C3AED; }
```

---

### 8. Crimson Red (`#DC2626`)
**Buton (`QPushButton`):**
```css
QPushButton { background-color: #DC2626; color: #FFFFFF; border-radius: 6px; padding: 6px 12px; font-weight: bold; }
QPushButton:hover { background-color: #B91C1C; }
```
**Kart (`QFrame#roleCard`):**
```css
QFrame#roleCard { background-color: #DC2626; border: 1px solid #B91C1C; border-radius: 16px; }
```
**Ekran Arka Planı (`QWidget#HomeScreen`):**
```css
QWidget#HomeScreen { background-color: #DC2626; }
```

---

### 9. Rose Crimson (`#E11D48`)
**Buton (`QPushButton`):**
```css
QPushButton { background-color: #E11D48; color: #FFFFFF; border-radius: 6px; padding: 6px 12px; font-weight: bold; }
QPushButton:hover { background-color: #BE123C; }
```
**Kart (`QFrame#roleCard`):**
```css
QFrame#roleCard { background-color: #E11D48; border: 1px solid #BE123C; border-radius: 16px; }
```
**Ekran Arka Planı (`QWidget#HomeScreen`):**
```css
QWidget#HomeScreen { background-color: #E11D48; }
```

---

### 10. Amber Gold (`#D97706`)
**Buton (`QPushButton`):**
```css
QPushButton { background-color: #D97706; color: #FFFFFF; border-radius: 6px; padding: 6px 12px; font-weight: bold; }
QPushButton:hover { background-color: #B45309; }
```
**Kart (`QFrame#roleCard`):**
```css
QFrame#roleCard { background-color: #D97706; border: 1px solid #B45309; border-radius: 16px; }
```
**Ekran Arka Planı (`QWidget#HomeScreen`):**
```css
QWidget#HomeScreen { background-color: #D97706; }
```

---

### 11. Warm Bronze & Gold (`#423828` + `#FBBF24` yazı)
**Buton (`QPushButton`):**
```css
QPushButton { background-color: #423828; color: #FBBF24; border-radius: 6px; padding: 6px 12px; font-weight: bold; }
QPushButton:hover { background-color: #524632; }
```
**Kart (`QFrame#roleCard`):**
```css
QFrame#roleCard { background-color: #423828; border: 1px solid #524632; border-radius: 16px; }
```
**Ekran Arka Planı (`QWidget#HomeScreen`):**
```css
QWidget#HomeScreen { background-color: #423828; }
```

---

### 12. Sunset Orange (`#EA580C`)
**Buton (`QPushButton`):**
```css
QPushButton { background-color: #EA580C; color: #FFFFFF; border-radius: 6px; padding: 6px 12px; font-weight: bold; }
QPushButton:hover { background-color: #C2410C; }
```
**Kart (`QFrame#roleCard`):**
```css
QFrame#roleCard { background-color: #EA580C; border: 1px solid #C2410C; border-radius: 16px; }
```
**Ekran Arka Planı (`QWidget#HomeScreen`):**
```css
QWidget#HomeScreen { background-color: #EA580C; }
```

---

### 13. Charcoal Dark (`#18181B`)
**Buton (`QPushButton`):**
```css
QPushButton { background-color: #18181B; color: #E4E4E7; border-radius: 6px; padding: 6px 12px; font-weight: bold; }
QPushButton:hover { background-color: #27272A; }
```
**Kart (`QFrame#roleCard`):**
```css
QFrame#roleCard { background-color: #18181B; border: 1px solid #27272A; border-radius: 16px; }
```
**Ekran Arka Planı (`QWidget#HomeScreen`):**
```css
QWidget#HomeScreen { background-color: #18181B; }
```

---

### 14. Slate Gray (`#475569`)
**Buton (`QPushButton`):**
```css
QPushButton { background-color: #475569; color: #FFFFFF; border-radius: 6px; padding: 6px 12px; font-weight: bold; }
QPushButton:hover { background-color: #334155; }
```
**Kart (`QFrame#roleCard`):**
```css
QFrame#roleCard { background-color: #475569; border: 1px solid #334155; border-radius: 16px; }
```
**Ekran Arka Planı (`QWidget#HomeScreen`):**
```css
QWidget#HomeScreen { background-color: #475569; }
```

---

### 15. Soft Ice Surface (`#F1F5F9`)
**Buton (`QPushButton`):**
```css
QPushButton { background-color: #F1F5F9; color: #0F172A; border: 1px solid #CBD5E1; border-radius: 6px; padding: 6px 12px; font-weight: bold; }
QPushButton:hover { background-color: #E2E8F0; }
```
**Kart (`QFrame#roleCard`):**
```css
QFrame#roleCard { background-color: #F1F5F9; border: 1px solid #CBD5E1; border-radius: 16px; }
```
**Ekran Arka Planı (`QWidget#HomeScreen`):**
```css
QWidget#HomeScreen { background-color: #F1F5F9; }
```

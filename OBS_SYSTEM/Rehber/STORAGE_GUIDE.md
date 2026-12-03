
# OBS - Storage Katmanı

## 1. Storage Nedir?

Storage katmanı, uygulamanın verilerini TXT dosyalarında
saklamaktan ve gerektiğinde bu verilere erişmekten sorumludur.

## 2. UserStorage

Kullanıcı bilgilerini yönetir.

### Kullanılan Dosya

data/users.txt

### Veri Formatı

Her satır bir kullanıcıyı temsil eder.

Format:
ID|NAME|EMAIL

Örnek:
1|Ali|ali@example.com
2|Ayse|ayse@example.com

### Fonksiyonlar

- addUser(): Yeni kullanıcı ekler.
- findUserById(): ID üzerinden kullanıcı arar.
- getAllUsers(): Bütün kullanıcıları getirir.
- removeUser(): ID üzerinden kullanıcı siler.

### Çalışma Mantığı

1. Program başladığında TXT dosyasındaki veriler okunur.
2. Veriler std::vector içerisinde RAM'e yüklenir.
3. Okuma işlemleri RAM üzerinden gerçekleştirilir.
4. Ekleme ve silme işlemlerinde TXT dosyası güncellenir.

## 3. Kullanılan C++ Teknolojileri

- std::vector: Kullanıcıları bellekte tutar.
- std::ifstream: Dosyadan veri okur.
- std::ofstream: Dosyaya veri yazar.
- std::string: Metinsel verileri tutar.

## 4. Önemli Not

Storage katmanı veri saklama ve erişim işlemlerini gerçekleştirir.
Verilerle ilgili hesaplamalar ve iş kuralları Service katmanında bulunur.


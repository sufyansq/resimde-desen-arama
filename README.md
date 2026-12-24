# Resimde Desen Arama (C11 — 2D Karakter Matrisi Eşleştirme)

Atatürk Üniversitesi Mühendislik Fakültesi — Yazılım Mühendisliği  
**Ders:** Algoritma ve Programlamaya Giriş (Proje-1: Resimde Desen Arama)  
**Geliştirici:** Sufian Samih Abedalqader ALQATAWNA (`230710077`)  
**Teknoloji:** C11 (Standart C Kütüphanesi, global değişken yok)

`25×80` boyutlarındaki karakter tabanlı bir resim (`resim.txt`) içerisinde, zemini boşluk (`' '`) karakterlerinden oluşan maksimum `15×20` boyutlarındaki desenleri (`desenler.txt`) yukarıdan aşağıya, soldan sağa tarayarak ilk eşleşmenin sol-üst köşe `(satir,sutun)` koordinatlarını bulan C uygulamasıdır.

---

## Örnek Çıktı (`resim.txt` + `desenler.txt`)

```text
Kod     Koordinatlar
----    ------------
12      (1,12)
122     Bulunamadi
10      (1,41)
1       (2,23)
19      (4,72)
```

> Koordinatlar **1 tabanlıdır**: ilk sayı **satır**, ikinci sayı **sütun** numarasını gösterir. Desen içindeki boşluk karakteri (`' '`) zemin (joker) kabul edilir.

---

## Algoritma ve Tasarım Özellikleri

- **Global Değişkensiz Modüler Yapı:** Tüm dosya okuma, arama ve raporlama işlemleri ayrı altprogramlara (`resim_oku`, `desenleri_oku`, `desen_ara`, `sonuclari_yazdir`, `satir_sonu_temizle`) bölünmüştür.
- **İki Boyutlu Diziler & Dinamik Bellek:** Resim `char resim[25][81]` matrisinde, desen listesi `calloc`/`free` ile dinamik ayrılan `Desen` dizisinde tutulur.
- **Erken Çıkış Optimizasyonu:** İlk uyumsuz karakterde iç döngüden `break` ile çıkılır; ilk tam eşleşmede arama sonlandırılarak sol-üst köşe koordinatı döndürülür.
- **Platformdan Bağımsız Satır Okuma:** Windows (`\r\n`) ve Linux (`\n`) satır sonlarını güvenli biçimde temizler; 80 karakterlik resim satırlarını kesmeden okur.

---

## Kurulum ve Çalıştırma

Program varsayılan olarak çalışma dizinindeki `resim.txt` ve `desenler.txt` dosyalarını okur (isteğe bağlı olarak komut satırından farklı dosya yolları da verilebilir).

### Windows (PowerShell + MinGW / gcc)
```powershell
gcc -std=c11 -Wall -Wextra -Wpedantic src/main.c -o desen_arama.exe
.\desen_arama.exe
```

### Linux / macOS
```bash
make
./desen_arama
```

İsteğe bağlı özel dosya yollarıyla:
```bash
./desen_arama resim.txt desenler.txt
```

---

## Proje Klasör Yapısı

```text
resimde-desen-arama/
├── README.md
├── Makefile
├── .gitignore
├── resim.txt                                # 25×80 örnek karakter resmi
├── desenler.txt                             # 5 örnek desen tanımı (12, 122, 10, 1, 19)
├── docs/
│   ├── Resimde_Desen_Arama_Raporu.pdf       # Düzeltilmiş tam rapor (Analiz, Tasarım, Programcı & Kullanıcı Kataloğu)
│   ├── Resimde_Desen_Arama_Raporu.docx      # Düzenlenebilir Word sürümü
│   └── Algo_Proje_Yonergesi.pdf             # Orijinal ders proje yönergesi
└── src/
    └── main.c                               # Düzeltilmiş, uyarısız C11 kaynak kodu
```

---

## Rapor ve Dokümantasyon

Proje yönergesindeki tüm başlıkları (Kapak, Analiz, Tasarım, Sözde Kod, Programcı Kataloğu ve Kullanıcı Kataloğu) eksiksiz ve güncel çıktılarla içeren düzeltilmiş rapor [`docs/Resimde_Desen_Arama_Raporu.pdf`](docs/Resimde_Desen_Arama_Raporu.pdf) dosyasında yer almaktadır.

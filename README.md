Zachary Karate Kulübü Topluluk (Komün) Tespiti Projesi

1. Proje Amacı

Bu proje, Zachary Karate Club adlı klasik sosyal ağ verisi üzerinde farklı topluluk tespiti (community detection) algoritmalarını C programlama dili ile uygulamak ve karşılaştırmak amacıyla geliştirilmiştir.

Her algoritmanın amacı, graf üzerindeki düğümleri modularity (Q) değerini maksimize edecek şekilde topluluklara ayırmaktır.

⸻

2. Uygulanan Algoritmalar

    1. FastGreedy (Clauset–Newman–Moore)
        •   Her düğüm başlangıçta kendi topluluğundadır.
        •   Her adımda, iki topluluk birleştirilir ve ΔQ (modularity artışı) en büyük olacak birleşme seçilir.
        •   İşlem, daha fazla iyileşme sağlanamayıncaya kadar sürer.

    2. Louvain Yöntemi
        •   İki fazlı bir yaklaşımdır:
            Faz 1: Düğümler, komşu topluluklara taşınarak modularity artışı denenir.
            Faz 2: Bulunan topluluklar süper düğümler haline getirilip grafik sıkıştırılır.
        •   İşlem, Q değeri artık artmayıncaya kadar tekrarlanır.

    3. Label Propagation Algoritması (LPA)
        •   Asenkron çalışan, "çoğunluğa uyma" prensibine dayalı hızlı bir algoritmadır.
        •   Her düğüm, komşuları arasında en sık görülen etiketi (topluluğu) benimser.
        •   Özellikler:
            - Stability Fix: Eşitlik durumunda mevcut etiketi koruyarak tek bir dev komün oluşmasını engeller.
            - Multi-Run: Algoritma rastgeleliği minimize etmek için 10 kez çalıştırılır ve en yüksek Q değerine sahip sonuç seçilir.

    4. Özgün (Kendi Geliştirilen) Algoritma – MyAlgo (Common Neighbor)
        •   Bu proje kapsamında geliştirilmiş özgün bir topluluk tespiti yöntemidir.
        •   Louvain veya FastGreedy’den farklı olarak, "Ortak Komşu" (Common Neighbor) benzerliğini temel alır.
        •   Sadece Q artışına değil, düğümlerin sosyal bağ kuvvetine (ortak arkadaş sayısı) göre birleştirme kararı verir.
        •   Hibrit ve anlaşılır bir yaklaşım sergiler.

3. Veri Kümesi 
    •   Zachary Karate Club verisi:
    •   34 düğüm (kulüp üyeleri)
    •   78 kenar (arkadaşlık ilişkileri)
    •   Grafik yönsüz (undirected) bir yapıya sahiptir.
    •   Veriler data/karate_edges.txt dosyasından komşuluk matrisi (adjacency matrix) olarak okunur.

4. Proje Dosya Yapısı

    .
    ├── data/               # Veri dosyaları klasörü
    │   └── karate_edges.txt    # Kenar listesi (input verisi)
    │
    ├── include/            # Başlık (Header) dosyaları (.h)
    │   ├── fastgreedy.h
    │   ├── graph.h
    │   ├── label.h
    │   ├── louvain.h
    │   ├── modularity.h
    │   └── myalgo.h
    │
    ├── src/                # Kaynak kod dosyaları (.c)
    │   ├── fastgreedy.c        # FastGreedy algoritması kodları
    │   ├── graph.c             # Graf okuma ve matris oluşturma
    │   ├── label.c             # Label Propagation (LPA) algoritması
    │   ├── louvain.c           # Louvain algoritması kodları
    │   ├── main.c              # Ana program (Algoritmaları çalıştırır)
    │   ├── modularity.c        # Modularity (Q) hesaplama
    │   └── myalgo.c            # Özgün (Common Neighbor) algoritma
    │
    ├── Makefile            # Derleme kuralları dosyası
    ├── README.md           # Proje dokümantasyonu
    └── karate              # Derleme sonrası oluşan çalıştırılabilir dosya

5. Derleme ve Çalıştırma

    Tüm projeyi derlemek için:
        make

    Derlenmiş projeyi çalıştırmak için:
        ./karate

    Tüm projeyi derlemek ve çalıştırmak için:
        make run

6. Program Çıktısı

Program çalıştırıldığında her algoritma için:
    •   Her düğümün ait olduğu topluluk numaraları
    •   Toplam modularity (Q) değeri
    •   Karşılaştırma tablosu
ekrana yazdırılır.

    === FastGreedy Sonuc ===
    Modularity Q = 0.380671
    Komunler:
    Komun 1: 1 5 6 7 11 12 17 20 
    Komun 2: 2 3 4 8 10 13 14 18 22 
    Komun 3: 9 15 16 19 21 23 24 25 26 27 28 29 30 31 32 33 34 

    === Louvain Sonuc ===
    Modularity Q = 0.418803
    Komunler:
    Komun 1: 1 2 3 4 8 10 12 13 14 18 20 22 
    Komun 2: 5 6 7 11 17 
    Komun 3: 9 15 16 19 21 23 27 30 31 33 34 
    Komun 4: 24 25 26 28 29 32 

    === Label Propagation Sonuc (10 Tekrarin En Iyisi) ===
    Modularity Q = 0.371466
    Komunler:
    Komun 1: 1 2 3 4 8 12 13 14 18 20 22 
    Komun 2: 5 6 7 11 17 
    Komun 3: 9 10 15 16 19 21 23 24 25 26 27 28 29 30 31 32 33 34 

    === Özel Algoritma (Common Neighbor) ===
    Modularity Q = 0.394395
    Komunler:
    Komun 1: 1 2 3 4 8 9 10 12 13 14 18 20 22 31 
    Komun 2: 5 6 7 11 17 
    Komun 3: 15 16 19 21 23 24 25 26 27 28 29 30 32 33 34 

7. Değerlendirme Ölçütü – Modularity (Q)

    Topluluk tespitinin başarısı modularity değeri ile ölçülür.
    Q değeri arttıkça topluluk yapısı daha belirgin hale gelir.
    Bu projede Louvain yöntemi genellikle en yüksek Q değerini vermektedir, ancak özgün algoritma (MyAlgo) anlamlı sosyal kümeler oluşturmasıyla dikkat çeker.

8. Geliştirici

    Bu proje, [Yusuf Bahçeci] tarafından
    [Veri Yapısı ve Algoritmalar] dersi kapsamında geliştirilmiştir.

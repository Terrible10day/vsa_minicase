# Verilənlər strukturları və alqoritmlər: lablar və mini-case

**Tələbə:** Elgün Rəfiyev | **Dil:** C++17

| Fayl | Nədir |
|---|---|
| `Lablar/` | I hissə: semestr boyu yazılan laboratoriya işlərinin kodları |
| `magaza.cpp` | II hissə, Variant B: məhsul çeşidləmə və qiymət aralığında axtarış |
| `index.html` | Kodun addım-addım vizual izahı, brauzerdə internetsiz açılır |

## İşə salmaq

```powershell
g++ -std=c++17 -O2 magaza.cpp -o magaza
.\magaza
```

## I hissə: laboratoriya işləri

Hər lab bir fayldadır, tapşırıqlar menyudan seçilir.

| Fayl (`Lablar/`) | Tapşırıqlar |
|---|---|
| `lab1.cpp` | Matrisin transpozu, iki matrisin cəmi, determinant (2×2 və 3×3), birtərəfli bağlı siyahı |
| `lab2.cpp` | Playlist (bağlı siyahı), brauzer tarixçəsi (stek), hava limanı növbəsi (növbə) |
| `lab3.cpp` | Aptek növbəsi, avtobus dayanacağı (iki növbə ilə prioritet) |
| `lab4.cpp` | Heş cədvəli, açıq ünvanlama (komanda işi, Tapşırıq 2) |

Təhvildən sonra edilən düzəlişlər:

- `lab1.cpp`: kvadrat olmayan matrislərin cəmi düzgün çap olunur, determinant yalnız 2×2 və 3×3 qəbul edir, boş siyahıdan silmə proqramı dayandırmır.
- `lab2.cpp`: playlist menyusunda 8 (Exit) proqramdan çıxarır.
- `lab3.cpp`: menyuda hərf yazılanda sonsuz dövr yaranmır.

Laboratoriya 4-ün komandası: Səid Saruxanov, Nicat Orucov, Elgün Rəfiyev.

## II hissə, Variant B

### 1. Problem analizi və struktur seçimi

Məhsullar qiymətə görə düzülür, eyni qiymətli məhsulların əvvəlki reytinq sırası isə qalmalıdır. Deməli, alqoritm həm stabil, həm də sürətli olmalıdır.

| Alqoritm | Stabil | 100 000 təsadüfi məhsul | Əlavə yaddaş |
|---|---|---|---|
| Insertion Sort | Bəli | 35 363 ms | O(1) |
| **Merge Sort** | **Bəli** | **104 ms** | O(n) |
| Quick Sort | Xeyr | 14.9 ms | orta O(log n) |

**Seçim: Merge Sort.** Quick Sort daha sürətlidir, amma reytinq sırasını pozur. Insertion Sort sıranı saxlayır, amma çox yavaşdır. Merge Sort hər iki tələbi ödəyir, əvəzində O(n) əlavə yaddaş istəyir.

Məhsullar `vector`-da saxlanılır, çünki ikili axtarış istənilən elementə O(1) müraciət tələb edir.

### 2. Mənbə kodu

Çeşidləmə və axtarış üçün hazır funksiyalar (`std::sort`, `std::lower_bound` və s.) istifadə olunmayıb.

| Funksiya | Nə edir |
|---|---|
| `insertionSort` | Hər elementi soldakı sıralı hissədə öz yerinə qoyur |
| `mergeSort`, `birlesdir` | Siyahını yarıya bölür, sonra iki sıralı yarını birləşdirir. Bərabərlikdə (`<=`) soldakı götürülür, stabillik buradan gəlir |
| `quickSort` | Ortadakı elementi pivot götürür, kiçikləri sola, böyükləri sağa keçirir |
| `ilkYer` | İkili axtarış: qiyməti verilən ədəddən kiçik olmayan ilk məhsulun yeri |
| `araliqTap` | `ilkYer` ilə aralığın əvvəlini və sonunu tapır |
| `pozulanSay` | Eyni qiymətli qonşularda sırası pozulan yerləri sayır |
| `testler`, `suretOlc` | Testlər və vaxt ölçməsi |

Kodun hansı sıra ilə işlədiyi `index.html` faylında addım-addım göstərilir.

### 3. Testlər

Menyuda 7 seçilir. 9 ssenari, cəmi 21 yoxlama. Nəticə: hamısı keçdi.

1. Boş siyahı
2. Tək element
3. Təkrarlanan qiymətlər
4. Mənfi və sıfır
5. Artıq sıralı
6. Tərs sıralı
7. Qiymət aralığı, sərhədlər daxil
8. Aralıqda məhsul yoxdur
9. Boş siyahıda axtarış

### 4. Nəzəri və empirik performans

| Əməliyyat | Ən yaxşı (Ω) | Orta (Θ) | Ən pis (O) |
|---|---|---|---|
| Insertion Sort | n | n² | n² |
| Merge Sort | n log n | n log n | n log n |
| Quick Sort | n log n | n log n | n² |
| İkili axtarış (`ilkYer`) | log n | log n | log n |

Vaxt `chrono` ilə ölçülüb (menyuda 8), hər ölçmə bir dəfə edilib. Intel Core i5-13450HX, 16 GB RAM, Windows 11, g++ 16.2, `-O2`.

![Vaxtın N-dən asılılığı](qrafik.svg)

Vaxt, ms:

| Giriş | Alqoritm | N = 1 000 | N = 10 000 | N = 100 000 | Pozulan sıra (N = 100 000) |
|---|---|---|---|---|---|
| Təsadüfi | Insertion | 2.5 | 332 | 35 363 | 0 |
| Təsadüfi | Merge | 0.73 | 12.2 | 104 | 0 |
| Təsadüfi | Quick | 0.10 | 1.2 | 14.9 | 40250 |
| Artan | Insertion | 0.01 | 0.13 | 1.4 | 0 |
| Artan | Merge | 0.68 | 10.1 | 97.7 | 0 |
| Artan | Quick | 0.03 | 0.30 | 3.6 | 40000 |
| Azalan | Insertion | 5.0 | 689 | 68 732 | 0 |
| Azalan | Merge | 0.68 | 5.7 | 105 | 0 |
| Azalan | Quick | 0.04 | 0.36 | 4.1 | 40001 |

- Təsadüfi girişdə N 10 dəfə artanda (10 000-dən 100 000-ə) Insertion təxminən 106 dəfə yavaşlayır: bu, n² ilə uyğundur.
- Artan girişdə ən sürətlisi Insertion Sort-dur, çünki heç nəyi sürüşdürmür.
- Insertion və Merge heç vaxt sıranı pozmur, Quick isə pozur.

### 5. Texniki refleksiya və AI bəyanatı

**Əsas məhdudiyyət:** Quick Sort ən sürətli alqoritm oldu, amma eyni qiymətli məhsulların reytinq sırasını pozdu (100 000 təsadüfi məhsulda 40 250 yerdə). Ona görə daha yavaş, amma stabil olan Merge Sort seçildi.

**Kodun sadələşdirilməsi:** layihənin ilk versiyası çox fayllı və qarışıq idi. Onu sıfırdan, bir `.cpp` faylında və sadə funksiyalarla yenidən qurduq.

**N > 10⁷ üçün nə dəyişərdim:**

1. `birlesdir` hər çağırışda yeni `vector` yaradır. Bir dəfə yaradılan ortaq massiv daha sürətli olar.
2. Bütöv məhsulları deyil, yalnız qiyməti və məhsulun nömrəsini köçürərdim.
3. Məlumat yaddaşa sığmasa, hissələri ayrıca çeşidləyib faylda birləşdirərdim (xarici Merge Sort).

**AI şəffaflıq bəyanatı.** Bu işdə Claude (Anthropic) aşağıdakılar üçün istifadə olunub:

| İş | Claude-dan necə istifadə olunub |
|---|---|
| Alqoritmlər | Insertion Sort, Merge Sort və Quick Sort alqoritmlərinin dəqiq öyrənilməsi |
| Mini-case kodu | `magaza.cpp` Claude ilə yazılıb, tələbləri mən qoymuşam və kodu yoxlamışam |
| Repo | Reponun və `README.md` faylının hazırlanması |
| Vizual səhifə | `index.html` faylının yaradılması və vizuallaşdırma |
| Ölçmələr | Testlərin vaxtının ölçülməsi və qrafikin çıxarılması |
| Lablar | Öz lab kodlarımın bir yerə yığılması və kiçik səhvlərin düzəldilməsi |

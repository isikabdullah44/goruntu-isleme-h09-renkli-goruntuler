# Renk Uzayları

**RGB:** Kırmızı, yeşil ve mavi kanallardan oluşur; kameraların ve ekranların doğrudan kullandığı uzaydır. Basit ve hızlıdır. Dezavantajı, parlaklık ile rengin üç kanala birlikte dağılmasıdır: ışık değişince üç kanal da değişir. Bu yüzden renk ile ayırma (ör. ten tespiti) RGB'de aydınlatmaya çok duyarlıdır. OpenCV kanalları BGR sırasıyla tutar.

**Gri (Grayscale):** Tek kanal, `Y = 0.299R + 0.587G + 0.114B`. Bellek ve işlem maliyeti en düşüktür. Renk bilgisi kaybolur. Kenar bulma, eşikleme, morfoloji, Hough gibi rengin gerekmediği işlemlerde kullanılır.

**HSV / HSI:** Ton (H), doygunluk (S) ve parlaklık (V ya da I) ayrı kanallardadır. İnsanın rengi algılayışına daha yakındır. Belli bir rengi seçmek (kırmızı işaret, ten, yeşil alan) çok kolaylaşır, çünkü çoğu zaman yalnızca H aralığı vermek yeterlidir. Dezavantajları: H dairesel bir değerdir (0 ile 359 yan yanadır, kırmızı iki uçta), doygunluk düşükken H anlamsızlaşır. OpenCV'de H 0–179 aralığında tutulur. HSI'da parlaklık üç kanalın ortalamasıdır, HSV'de en büyüğüdür.

**YUV / YCbCr:** Parlaklık (Y) ve iki renk farkı kanalı (U, V ya da Cb, Cr). Göz parlaklığa renkten daha duyarlı olduğu için renk kanalları düşük çözünürlükle saklanabilir; video sıkıştırmada (JPEG, MPEG, 4:2:0) bu yüzden kullanılır. Ten rengi Cb–Cr düzleminde dar bir bölgede toplandığı ve Y'den büyük ölçüde bağımsız olduğu için ten tespitinde çok kullanılır.

**CIE Lab:** L parlaklık, a yeşil–kırmızı, b mavi–sarı eksenidir. Cihazdan bağımsızdır ve algısal olarak yaklaşık düzgündür: iki renk arasındaki Öklid uzaklığı (ΔE), insanın algıladığı farka yakındır. Renk farkı ölçmede, renk düzeltmede ve renk tabanlı bölütlemede kullanılır. Dezavantajı, dönüşümün (gama düzeltmesi, XYZ ara uzayı, küp kök) RGB ve HSV'ye göre daha pahalı olmasıdır.

## Hangi problemde hangisi?

| Problem | Uygun uzay |
|---|---|
| Kenar bulma, eşikleme, morfoloji | Gri |
| Belli bir rengi ayırma (trafik işareti, nesne takibi) | HSV |
| Ten tespiti | YCbCr, HSV |
| Video ve görüntü sıkıştırma | YUV / YCbCr |
| Renk farkı ölçme, renk düzeltme | Lab |
| Görüntüleme, kamera verisi | RGB |

<div dir="rtl">

# كرة النخلة · Nakhla Football

[English version](README.en.md)

لعبة كرة قدم أصلية، مستوحاة من أجواء ألعاب كرة القدم في أواخر التسعينات. نبنيها من الصفر بلغة <span dir="ltr">C++</span> وبمساعدة الذكاء الاصطناعي، وفي كل فيديو نضيف شيئًا جديدًا.

تعمل بدون إنترنت على **ويندوز وماك ولينكس**، وهي مجانية ومفتوحة المصدر. الاسم واللاعبون والملابس والملعب والإعلانات كلها من تصميمنا.

![اللعبة بعد الفيديو الأول](docs/ep-01.png)

## حمّل اللعبة والعبها

**الخطوة 1: حمّل المشروع.** اضغط زر **Code** الأخضر في أعلى الصفحة، ثم **Download ZIP**، ثم فك الضغط عن الملف.

**الخطوة 2: ثبّت الأدوات**، مرة واحدة فقط:

| جهازك | ماذا تحتاج |
|---|---|
| ويندوز | برنامج [Visual Studio](https://visualstudio.microsoft.com/) المجاني (Community)، واختر عند التثبيت <span dir="ltr">Desktop development with C++</span> |
| ماك | الأمر <code dir="ltr">xcode-select --install</code> وبرنامج [CMake](https://cmake.org/download/) (أو <code dir="ltr">brew install cmake</code>) |
| لينكس | الأمر الموجود في الأسفل |

**الخطوة 3: شغّل اللعبة.** افتح نافذة الأوامر داخل مجلد المشروع واكتب الأوامر التالية. في أول مرة تحتاج إلى إنترنت، لأن مكتبة الرسم raylib تنزل تلقائيًا. بعدها تلعب بدون إنترنت.

**ويندوز** (افتح <span dir="ltr">Developer PowerShell for VS</span> من قائمة ابدأ):

<div dir="ltr">

```powershell
cmake -S . -B build
cmake --build build --config Release
build\Release\nakhla.exe
```

</div>

**ماك:**

<div dir="ltr">

```bash
./play.sh
```

</div>

**لينكس** (أوبونتو وما يشبهه):

<div dir="ltr">

```bash
sudo apt install build-essential cmake libasound2-dev libx11-dev libxrandr-dev libxi-dev libgl1-mesa-dev libglu1-mesa-dev libxcursor-dev libxinerama-dev libwayland-dev libxkbcommon-dev
./play.sh
```

</div>

## التحكم

| | لوحة المفاتيح | يد التحكم |
|---|---|---|
| الركض | الأسهم أو <span dir="ltr">W A S D</span> | العصا اليسرى أو أزرار الاتجاهات |
| الركض السريع | <span dir="ltr">Shift</span> أو المسافة | <span dir="ltr">R1</span> أو <span dir="ltr">R2</span> |
| عرض طبقات الملعب واحدة واحدة | <span dir="ltr">L</span> | |
| البدء من جديد | <span dir="ltr">R</span> | |
| ملء الشاشة | <span dir="ltr">F</span> | |

> **بصراحة:** كتبنا دعم يد التحكم، لكننا لم نجربه بعد على يد حقيقية. إذا جربته فأخبرنا: ما نوع اليد؟ وهل اشتغلت؟

## ماذا يضيف كل فيديو؟

| الفيديو | النسخة | الجديد |
|---|---|---|
| 1 | `ep-01` | الملعب والمدرجات والكاميرا الجانبية، ولاعب واحد يركض بالكرة |

لا يوجد تمرير ولا تسديد حتى الآن. هذا موضوع الفيديو الثاني.

كل فيديو له نسخة محفوظة، حتى ترى اللعبة كما كانت في ذلك الفيديو. لهذا تحتاج إلى برنامج [Git](https://git-scm.com/):

<div dir="ltr">

```bash
git clone https://github.com/ramialkaro/nakhla-football.git
cd nakhla-football
./play.sh ep-01
```

</div>

على ويندوز اكتب <code dir="ltr">git checkout ep-01</code> بدل السطر الأخير، ثم أوامر ويندوز الموجودة في الأعلى.

## اصنع نسختك

1. افتح الملف [<span dir="ltr">src/sim.h</span>](src/sim.h). في أوله أرقام مثل سرعة اللاعب <code dir="ltr">kSprintSpeed</code>.
2. غيّر رقمًا واحدًا، مثلًا من <span dir="ltr">8.4</span> إلى <span dir="ltr">20</span>.
3. شغّل اللعبة من جديد وشاهد الفرق.

| الملف | ماذا يوجد فيه |
|---|---|
| [<span dir="ltr">src/sim.h</span>](src/sim.h) | قواعد اللعبة: السرعة والتحكم بالكرة |
| [<span dir="ltr">src/main.cpp</span>](src/main.cpp) | الرسم والألوان والكاميرا والأزرار |
| [<span dir="ltr">tests/</span>](tests) | فحوصات تتأكد أن القواعد صحيحة |
| [<span dir="ltr">prompts/ep-01.md</span>](prompts/ep-01.md) | ما طلبناه من الذكاء الاصطناعي في الفيديو الأول |
| [<span dir="ltr">record.sh</span>](record.sh) | يصوّر اللعبة للفيديو، بالعرض أو بالطول (على ماك ولينكس، ويحتاج إلى <span dir="ltr">ffmpeg</span>) |

## عندك فكرة؟

اكتبها في تعليقات الفيديو، أو [افتح Issue هنا](https://github.com/ramialkaro/nakhla-football/issues/new). اكتب بالعربي، بأي لهجة تحب. وإذا لم تعمل اللعبة عندك، اكتب نوع جهازك وانسخ رسالة الخطأ.

## الرخصة

[MIT](LICENSE): استعمل المشروع وغيّره وشاركه كما تريد.

</div>

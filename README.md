# Semestral project cpp
Тема семестрального проект була взята з настільної гри "Catan", тобто семестральний проект це імплементація цієї гри в консолі.

### Використані технології
* Clang 14

### Посилання
* [Todoist work cycle](https://app.todoist.com/app/project/civilization-c-6VXp8jc85PHR9PHp)
* [Reference](https://www.catan.com/dawn-humankind)
* [Catan base rules](https://www.catan.com/sites/default/files/2021-06/catan_base_rules_2020_200707.pdf)
* [Catan](https://www.catan.com/catan)

## Description of the game EN
1. The island of Catan lies before you. The isle consists of 19 terrain tiles surrounded by ocean. Your goal is to settle on Catan, and expand your territory until it becomes the largest and most glorious in Catan.

2. There are five productive terrain types and one desert on Catan. Each terrain type produces a different type of resource (The desert produces nothing). Each resource you receive is represented by a card. Here’s what each terrain produces:
   * Hills Produce Brick
   * Forest produces Lumber
   * Mountains produce Ore
   * Fields produce Grain
   * Pasture produces Wool
   * Desert produces Nothing

3. You begin the game with 2 settlements and 2 roads. Each settlement is worth 1 victory point. You therefore start the game with 2 victory points! The first player to acquire 10 victory points on their turn wins the game.
4. To gain more victory points, you must build new roads and settlements and upgrade your settlements to cities. Each city is worth 2 victory points. To build or upgrade, you need to acquire resources.
5. How do you acquire resources? It’s simple. Each turn, you roll 2 dice to determine which terrain hexes produce resources. Each terrain hex is marked with a round number token. If, for example, a “10” is rolled, all terrain hexes with a “10” number token produce resources—in the illustration on the right, those terrain hexes are a mountains hex (ore) and a hills hex (brick).
6. You only collect resources if you own a settlement or city bordering these terrain hexes. In the illustration, the red settlement [A] borders the “10” mountains and orange settlement [B] borders the “10” hills. If a “10” is rolled, the red player receives 1 ore card and the orange player receives 1 brick card.
7. Since the settlements and cities usually border on 2-3 terrain types, they can “harvest” up to 3 different resources based on the dice roll. Here, the white settlement [C] borders on forest, mountains, and pasture. A settlement at [D] would only harvest the production from 2 terrain hexes (hills and mountains). Finally, a settlement at [E] would only harvest the production from 1 terrain hex (pasture). However [E] is also at a wool harbor.
8. Since it’s impossible for you to have settlements adjacent to all terrain hexes and number tokens, you may receive certain resources only at rare intervals—or never. This is tough, because building requires specific resource combinations.
9. For this reason, you can trade with other players. Make them an offer! A successful trade might yield you a big build!
10. You can only build a new settlement on an unoccupied intersection if you have a road leading to that intersection and the nearest settlement is at least two intersections away
11. Carefully consider where you build settlements. The numbers on the round tokens are depicted in varying sizes. They also have dots (pips) below the numbers. The taller the depicted number, and the more pips it has, the more likely that number is to be rolled. The red numbers 6 and 8 are the tallest numbers with the most pips; they are likely to be rolled most frequently. Bottom line: The more frequently a number is rolled, the more often the hexes with those numbers produce resources. You should consider settling on hexes that have good potential for production (i.e. 6 and 8 vs. 2 and 12). However, these same high-producing hexes are often the primary target for the robber.

## Опис гри UA
1. Перед вами лежить острів Катан. Острів складається з 19 тайлів місцевості, оточених океаном. Ваша мета - оселитися на Катан і розширювати свою територію, поки вона не стане найбільшою і найславетнішою в Катан.

2. У грі Catan є п'ять продуктивних типів місцевості і одна пустеля. Кожен тип місцевості виробляє різні типи ресурсів (пустеля не виробляє нічого). Кожен ресурс, який ви отримуєте, представлений картою. Ось що виробляє кожна місцевість:
   * Пагорби виробляють цеглу
   * Ліс виробляє деревину
   * Гори виробляють руду
   * Поля дають зерно.
   * Пасовища дають вовну.
   * Пустеля не виробляє нічого

3. Ви починаєте гру з 2 поселеннями і 2 дорогами. Кожне поселення коштує 1 очко перемоги. Таким чином, ви починаєте гру з 2 очками перемоги! Перший гравець, який набере 10 переможних очок у свій хід, виграє гру.
4. Щоб отримати більше переможних очок, ви повинні будувати нові дороги і поселення, а також підвищувати рівень поселень до міст. Кожне місто коштує 2 переможних очки. Щоб будувати або покращувати, вам потрібно здобувати ресурси.
5. Як здобувати ресурси? Все дуже просто. Кожного ходу ви кидаєте 2 кубики, щоб визначити, які гекси місцевості дають ресурси. Кожен гекс місцевості позначений жетоном з круглим числом. Якщо, наприклад, випадає "10", то всі гексы місцевості з жетоном числа "10" дають ресурси - на ілюстрації праворуч це гекс гори (руда) і гекс пагорба (цегла).
6. Ви можете збирати ресурси, тільки якщо у вас є поселення або місто, що межує з цими гексами місцевості. На ілюстрації червоне поселення [A] межує з "10" горами, а помаранчеве поселення [B] - з "10" пагорбами. Якщо випадає "10", червоний гравець отримує 1 карту руди, а помаранчевий гравець отримує 1 карту цегли.
7. Оскільки поселення і міста зазвичай межують з 2-3 типами місцевості, вони можуть "збирати врожай" до 3 різних ресурсів на основі кидка кубика. Тут біле поселення [C] межує з лісом, горами і пасовищем. Поселення в [D] може збирати продукцію лише з 2 гексів місцевості (пагорбів і гір). Нарешті, поселення в [E] може збирати продукцію лише з 1 гексагону місцевості (пасовища). Однак [E] також знаходиться в порту вовни.
8. Оскільки у вас не може бути поселень, що прилягають до всіх гексів місцевості та жетонів чисел, ви можете отримувати певні ресурси лише через рідкісні проміжки часу - або взагалі ніколи. Це складно, адже для будівництва потрібні певні комбінації ресурсів.
9. З цієї причини ви можете торгувати з іншими гравцями. Зробіть їм пропозицію! Успішна торгівля може принести вам велику будівлю!
10. Ви можете побудувати нове поселення на вільному перехресті, тільки якщо у вас є дорога, що веде до цього перехрестя, а найближче поселення знаходиться щонайменше за два перехрестя від нього
11. Ретельно обміркуйте, де ви будуєте поселення. На круглих жетонах зображені числа різного розміру. Під цифрами також є крапки (піпси). Чим вище зображене число і чим більше у нього точок, тим більша ймовірність того, що це число випаде. Червоні числа 6 і 8 - це найвищі числа з найбільшою кількістю піпсів; вони, ймовірно, випадатимуть найчастіше. Підсумок: Чим частіше випадає число, тим частіше гекси з цим числом приносять ресурси. Вам слід подумати про те, щоб зупинитися на тих гексах, які мають хороший потенціал для видобутку (тобто 6 і 8 проти 2 і 12). Однак, ці ж самі високопродуктивні гекси часто є основною ціллю для грабіжника.

![Catan overview](./catan_rules_overview.png "catan overview")

### Work pipeline

1. Розроблення технічного завдання
2. Ознайомитися з інструментами для розробки
3. Створити проєкт та налаштувати систему збірки
4. Розробити ядро системи і API для роботи з ним. (Plugin pattern)
5. Написати тести для гри
6. (Розширення) Створити плагін для мультиплеєру

## Description
Гра цивілізація це single або multiplayer стратегія у якій порібно розвинути своє місто та захопити опонента/опонентів.
Дії відбуваються на карті яка генереється рандомно. У рандомних точках гравець може почати свою цивілізацію. Є чотири типи клітинок `земля`, `water`, `forest`, `mountains`, `beach` на кожній є доступні ресурси та можливості. Наприклад на клітинці `ground`, гравець може створити ферму та розвивати землеробство, для того щоб розможити робітників та створити армію. На клітинці `beach`

# Game scenes
Головне меню

## Features

### Ігрова мапа:
Мапа складається з клітинок, кожна клітинка має свій тип: 
* земля
* вода
* ліси
* гори

### Створення та розвиток міст:
* Заснування міста: Можливість гравця заснувати місто на обраній клітинці, вона буде доступна лише тоді якщо алгоритм її визначить, як клітинку на якій можливо заснувати місто. Ці точки згенеруються на заданій відстані одна від одної для того щоб збалансувати гру, бо один гравець може впритул занувати своє місто та не давати іншим гравцям розвиватися, маючи перевагу у ресурсах. 
* Розвиток міста: Збільшення населення міста та покращення інфраструктури (будівництво будівель, наприклад, ферм, шахт тощо).

### Ресурси та економіка:
* Збір ресурсів: Виробництво ресурсів (їжа, дерево, метал тощо) на основі типу місцевості та побудованих будівель.
* Витрати ресурсів: Використання ресурсів для будівництва, досліджень та підтримки армії.

### Дослідження та технології:
* Дослідження технологій: Дерево технологій, яке дозволяє гравцеві відкривати нові будівлі, юніти та покращення.

### Юніти та армія:
* Створення юнітів: Можливість створення бойових та не бойових юнітів (наприклад, воїнів, будівельників).
* Переміщення юнітів: Управління юнітами на мапі для дослідження та бойових дій.

### Бойова система:
* Бойові дії: Основна система боїв між юнітами різних цивілізацій або варварів.
* Захоплення міст: Можливість атакувати та захоплювати міста супротивника.

### Переможні умови:
* Досягнення певного рівня технологічного розвитку
* Захоплення всіх міст супротивників

### Інтерфейс користувача:
* Графічний інтерфейс: Базовий інтерфейс для управління грою (наприклад, міні-мапа, панель інформації про місто, юніти та ресурси).

###  Збереження та завантаження гри:
* Збереження прогресу: Можливість зберегти поточний стан гри та продовжити її пізніше.
* Завантаження гри: Можливість завантажити збережену гру.

## Мультиплеєр
Мультипраєр дає можливість створити сервер на якому буде якась кількість гравців (залежить від кількості імператорів). Щоб створити сервер гравцям потрібно бути у локальній мережі. Коли один з гравців створив сервер, цей сервер з'явиться у всіх користувачів гри. При вході на сервер гравець має змогу вибрати імператора. І далі, як у грі для одного гравця.

# Розробка
* Можливість створювати плагіни для гри. Це можуть бути: плагін для мультиплееру, або розширення мап 

### Клавіші керування грою
* `z` - приблизити
* `SHIFT + z` - віддалити
* `TAB` - show menu
* `s` - spectator
* `ARROW UP` - to move map camera up
* `ARROW DOWN` - to move map camera down
* `ARROW LEFT` - to move map camera left
* `ARROW RIGHT` - to move map camera right
* `ENTER` - вибрати клітинку
* `NUM 1` - 1. action
* `NUM 2` - 2. action
* `NUM 3` - 3. action
* `NUM 4` - 4. action
* `NUM 5` - 5. action
* `NUM 6` - 6. action
* `NUM 7` - 7. action
* `NUM 8` - 8. action
* `NUM 9` - 9. action


### Additional features

### Дипломатія:
* Базові дипломатичні відносини: Можливість укладати союзи або оголошувати війни іншим цивілізаціям.
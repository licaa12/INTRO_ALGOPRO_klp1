#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <windows.h>
#include <shellapi.h>

#define MAX_USER    100
#define MAX_HISTORY 500
#define NAME_SIZE   50
#define EMAIL_SIZE  50
#define PASS_SIZE   30
#define LINE_SIZE   200

//  STRUCT  
typedef struct {              
    char name[NAME_SIZE];
    char email[EMAIL_SIZE];
    char password[PASS_SIZE];
    int  age;
    char gender[7];           
} User;

typedef struct {              
    char email[EMAIL_SIZE];
    char emotion[20];
    int  score;
    char intensity[10];
} History;

typedef struct {              
    char label[20];
    char url[60];
} Sound;

// DATA   
char emotionNames[7][20] = {
    "Anxiety", "Angry", "Sad", "Nervous",
    "Overstimulate", "Loneliness", "Frustration"
};

char levelNames[3][10] = { "Rendah", "Sedang", "Tinggi" };
char hzRange[7][3][12] = {
    { "10-12 Hz", "7-9 Hz",  "4-7 Hz"  },   //Anxiety 
    { "9-11 Hz",  "7-9 Hz",  "5-7 Hz"  },   //Angry
    { "10-12 Hz", "9-11 Hz", "8-10 Hz" },   //Sad
    { "10-12 Hz", "8-10 Hz", "6-8 Hz"  },   //Nervous
    { "9-11 Hz",  "6-8 Hz",  "4-6 Hz"  },   //Overstimulate
    { "10-12 Hz", "9-11 Hz", "8-10 Hz" },   //Loneliness
    { "10-12 Hz", "8-10 Hz", "6-8 Hz"  }    //Frustration
};

char questions[7][10][100] = {
    { //Anxiety
        "Saat ini aku sulit menghentikan rasa khawatir.",
        "Aku merasa tegang dan sulit rileks.",
        "Pikiranku dipenuhi hal buruk yang mungkin terjadi.",
        "Aku merasa gelisah dan sulit diam.",
        "Aku mengkhawatirkan banyak hal sekaligus.",
        "Aku merasa akan terjadi sesuatu yang buruk.",
        "Aku mudah terkejut.",
        "Rasa khawatir ini mengganggu konsentrasiku.",
        "Aku sulit tenang walau tidak ada hal mendesak.",
        "Rasa khawatir ini terasa berat dikendalikan."
    },
    { //Angry
        "Saat ini aku merasa marah.",
        "Kemarahanku terasa kuat.",
        "Aku sulit meredakan kemarahan ini.",
        "Aku ingin melampiaskan amarah pada seseorang atau sesuatu.",
        "Hal kecil mudah membuatku tersulut.",
        "Tubuhku terasa panas atau rahangku menegang.",
        "Aku terus memikirkan hal yang membuatku marah.",
        "Aku sulit bersikap ramah pada orang sekitar.",
        "Aku harus menahan diri agar tidak bereaksi berlebihan.",
        "Kemarahan ini mengganggu aktivitasku."
    },
    { //Sad
        "Saat ini aku merasa sedih.",
        "Aku merasa ingin menangis.",
        "Aku sulit merasa bahagia.",
        "Aku merasa hampa.",
        "Aku tidak bersemangat melakukan apa pun.",
        "Aku sulit membayangkan hal baik ke depan.",
        "Aku merasa kecewa pada diriku sendiri.",
        "Dadaku terasa berat.",
        "Aku ingin menarik diri dari orang lain.",
        "Kesedihan ini terasa berat kutanggung."
    },
    { //Nervous
        "Saat ini aku merasa gugup",
        "Tanganku terasa dingin atau gemetar",
        "Jantungku berdebar lebih cepat",
        "Nafasku terasa pendek atau cepat",
        "Perutku terasa tidak enak",
        "Aku tidak tenang menghadapi apa yang akan datang",
        "Aku sulit fokus karena gugup",
        "Mulutku terasa kering",
        "Aku mudah salah bicara atau bertindak karena gugup",
        "Gugupku makin kuat saat memikirkan apa yang akan terjadi"
    },
    { //Overstimulate
        "Saat ini aku merasa terlalu banyak hal terjadi di sekitarku.",
        "Aku merasa kewalahan oleh banyaknya rangsangan di sekitarku.",
        "Suara di sekitarku terasa terlalu bising.",
        "Cahaya atau layar terasa terlalu menyilaukan dan melelahkan.",
        "Bau atau sentuhan di sekitarku terasa tidak nyaman.",
        "Kepalaku terasa penuh oleh terlalu banyak informasi.",
        "Aku gelisah saat banyak hal harus kuurus dalam waktu singkat.",
        "Aku sulit memusatkan perhatian karena terlalu banyak yang masuk ke pikiranku.",
        "Aku ingin menjauh dari keramaian, suara, atau layar.",
        "Aku lelah karena terus menerima rangsangan tanpa jeda."
    },
    { // Loneliness
        "Saat ini aku merasa kesepian.",
        "Aku merasa terisolasi dari orang lain.",
        "Aku merasa tidak punya teman untuk berbagi.",
        "Aku merasa tidak ada yang benar-benar memahamiku.",
        "Aku merasa tersisih dari orang-orang di sekitarku.",
        "Aku merasa sendirian meski berada di tengah banyak orang.",
        "Aku merasa tidak dekat dengan siapa pun.",
        "Aku merasa tidak ada orang yang bisa kuandalkan saat membutuhkan.",
        "Aku merasa tidak menjadi bagian dari kelompok mana pun.",
        "Aku merindukan kebersamaan dengan orang lain."
    },
    { // Frustration
        "Saat ini aku kesal karena ada yang menghalangiku.",
        "Usahaku terasa terus terhambat.",
        "Aku jengkel karena hal yang kuinginkan tidak kunjung tercapai.",
        "Aku tidak sabar menghadapi hambatan ini.",
        "Aku merasa hal ini seharusnya tidak sesulit ini.",
        "Aku terganggu karena rencanaku tidak berjalan sesuai harapan.",
        "Aku sulit menerima situasi yang tidak bisa kukendalikan.",
        "Aku ingin menyerah karena terus menemui kendala.",
        "Aku kesal pada diriku karena belum bisa mengatasinya.",
        "Rasa kesal ini membuatku sulit melanjutkan apa yang sedang kukerjakan."
    }
};


Sound sounds[7][3][3] = {
    { //Anxiety
        { {"10 Hz","https://www.youtube.com/watch?v=Dw0m9rJji7U"}, {"11 Hz","https://www.youtube.com/watch?v=VhWU4riSFSc"}, {"12 Hz","https://www.youtube.com/watch?v=6FvwXKoQKfw"} },
        { {"7 Hz","https://www.youtube.com/watch?v=7PirE1Gjbh8"},  {"8 Hz","https://www.youtube.com/watch?v=6r7I_N-pqKY"},  {"9 Hz","https://www.youtube.com/watch?v=c9aJ7jfPu54"} },
        { {"5 Hz","https://www.youtube.com/watch?v=QJhAmGjwzMU"},  {"6 Hz","https://www.youtube.com/watch?v=NVlxJRihpdE"},  {"7 Hz","https://www.youtube.com/watch?v=FBxB5bUvXVQ"} }
    },
    { // Angry
        { {"9 Hz","https://www.youtube.com/watch?v=OOy8st2bfPo"},  {"10 Hz","https://www.youtube.com/watch?v=Wo5QX90ytnE"}, {"11 Hz","https://www.youtube.com/watch?v=y0IdWgRNM4U"} },
        { {"7 Hz","https://www.youtube.com/watch?v=-MzSmYdFiNM"},  {"8 Hz","https://www.youtube.com/watch?v=kgYS3-dckjY"},  {"9 Hz","https://www.youtube.com/watch?v=z1MQFQlCcJE"} },
        { {"5 Hz","https://www.youtube.com/watch?v=3tkpXXkUWY8"},  {"6 Hz","https://www.youtube.com/watch?v=59KPgTgg65A"},  {"7 Hz","https://www.youtube.com/watch?v=7QPBdwkzO5Q"} }
    },
    { // Sad
        { {"10 Hz","https://www.youtube.com/watch?v=s2qvq6JsP0c"}, {"11 Hz","https://www.youtube.com/watch?v=fxvtlSTvX9Y"}, {"12 Hz","https://www.youtube.com/watch?v=Y7gxa-ipuOI"} },
        { {"9 Hz","https://www.youtube.com/watch?v=fGmjmZDQnZo"},  {"10 Hz","https://www.youtube.com/watch?v=14l_i33zSxo"}, {"11 Hz","https://www.youtube.com/watch?v=guPOd9n2gjQ"} },
        { {"8 Hz","https://www.youtube.com/watch?v=mDeT-rvyCPA"},  {"9 Hz","https://www.youtube.com/watch?v=i9eQp4LJvxk"},  {"10 Hz","https://www.youtube.com/watch?v=alNcOq9me0c"} }
    },
    { // Nervous
        { {"10 Hz","https://www.youtube.com/watch?v=SEumJZPA7EA"}, {"11 Hz","https://www.youtube.com/watch?v=CidLrL3I6JY"}, {"12 Hz","https://www.youtube.com/watch?v=CC7Y_8qVBXY"} },
        { {"8 Hz","https://www.youtube.com/watch?v=peooq4JO8xc"},  {"8/9/10 Hz","https://www.youtube.com/watch?v=tbX5has5B3k"}, {"10 Hz","https://www.youtube.com/watch?v=zrR3reCq564"} },
        { {"6 Hz","https://www.youtube.com/watch?v=WBJahbr9wL8"},  {"7 Hz","https://www.youtube.com/watch?v=GEBolJ3eK0Q"},  {"8 Hz","https://www.youtube.com/watch?v=pQrYEfcEiWs"} }
    },
    { // Overstimulate
        { {"9 Hz","https://www.youtube.com/watch?v=z1MQFQlCcJE"},  {"10 Hz","https://www.youtube.com/watch?v=kyEHH0bYezM"}, {"11 Hz","https://www.youtube.com/watch?v=TWEzG-shujs"} },
        { {"6 Hz","https://www.youtube.com/watch?v=FmYwpYKG1w4"},  {"7 Hz","https://www.youtube.com/watch?v=KlrnObUjA1U"},  {"8 Hz","https://www.youtube.com/watch?v=pQrYEfcEiWs"} },
        { {"4 Hz","https://www.youtube.com/watch?v=WUB076ERkc8"},  {"5 Hz","https://www.youtube.com/watch?v=DK1UkNsz0OA"},  {"4-6 Hz","https://www.youtube.com/watch?v=KL2-ppkNA-U"} }
    },
    { // Loneliness
        { {"10 Hz","https://www.youtube.com/watch?v=14l_i33zSxo"}, {"11 Hz","https://www.youtube.com/watch?v=qerTZOX-Nmg"}, {"12 Hz","https://www.youtube.com/watch?v=tLyXLtkmEe4"} },
        { {"9 Hz","https://www.youtube.com/watch?v=OOy8st2bfPo"},  {"10 Hz","https://www.youtube.com/watch?v=zrR3reCq564"}, {"11 Hz","https://www.youtube.com/watch?v=zfinkqkh1to"} },
        { {"8 Hz","https://www.youtube.com/watch?v=6r7I_N-pqKY"},  {"9 Hz","https://www.youtube.com/watch?v=c9aJ7jfPu54"},  {"10 Hz","https://www.youtube.com/watch?v=s2qvq6JsP0c"} }
    },
    { // Frustration
        { {"10 Hz","https://www.youtube.com/watch?v=Dw0m9rJji7U"}, {"11 Hz","https://www.youtube.com/watch?v=TWEzG-shujs"}, {"12 Hz","https://www.youtube.com/watch?v=kqna5SZzg-o"} },
        { {"8 Hz","https://www.youtube.com/watch?v=pQrYEfcEiWs"},  {"9 Hz","https://www.youtube.com/watch?v=OOy8st2bfPo"},  {"10 Hz","https://www.youtube.com/watch?v=Wo5QX90ytnE"} },
        { {"6 Hz","https://www.youtube.com/watch?v=PC7r9iZWExA"},  {"7 Hz","https://www.youtube.com/watch?v=A9ghJqHOSmQ"},  {"8 Hz","https://www.youtube.com/watch?v=6r7I_N-pqKY"} }
    }
};

//  INPUT USER 

int readLine(char text[], int size) {
    int length;
    int c;

    if (fgets(text, size, stdin) == NULL) {
        printf("\nInput berakhir. Program ditutup.\n");
        exit(0);
    }
    length = strlen(text);
    if (length > 0 && text[length - 1] == '\n') {
        text[length - 1] = '\0';
        return 1;
    }
    if (length < size - 1) {   
        return 1;
    }
    while ((c = getchar()) != '\n' && c != EOF) {
        
    }
    return 0;
}


void readText(char prompt[], char text[], int size) {
    do {
        printf("%s", prompt);
        if (readLine(text, size) == 1) {
            return;
        }
        printf("Input terlalu panjang (maksimal %d karakter). Coba lagi.\n", size - 1);
    } while (1);
}


int readInt(char prompt[], int min, int max) {
    char line[LINE_SIZE];
    int number;
    char extra;

    while (1) {
        printf("%s", prompt);
        if (readLine(line, sizeof(line)) == 0) {
            printf("Input terlalu panjang. Coba lagi.\n");
            continue;
        }
        if (sscanf(line, "%d %c", &number, &extra) == 1 && number >= min && number <= max) {
            return number;
        }
        printf("Input tidak valid. Masukkan angka dari %d sampai %d.\n", min, max);
    }
}

int sameText(char a[], char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i])) {
            return 0;
        }
        i++;
    }
    return a[i] == b[i];
}

// TAMPILAN
void printLine(void) {
    printf("====================================\n");
}

// FILE PROCESSING: AKUN  


int loadUsers(User users[]) {
    FILE *file = fopen("users.txt", "r");
    char line[LINE_SIZE];
    char *name, *email, *password, *age, *gender;
    int count = 0;

    if (file == NULL) {
        return 0;               
    }
    while (count < MAX_USER && fgets(line, sizeof(line), file) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        name = strtok(line, "|");
        email = strtok(NULL, "|");
        password = strtok(NULL, "|");
        age = strtok(NULL, "|");
        gender = strtok(NULL, "|");
        if (name == NULL || email == NULL || password == NULL) {
            continue;
        }
        snprintf(users[count].name, NAME_SIZE, "%s", name);
        snprintf(users[count].email, EMAIL_SIZE, "%s", email);
        snprintf(users[count].password, PASS_SIZE, "%s", password);
        if (age != NULL && gender != NULL) {
            users[count].age = atoi(age);
            snprintf(users[count].gender, 7, "%s", gender);
        } else {                
            users[count].age = 0;
            snprintf(users[count].gender, 7, "%s", "-");
        }
        count++;
    }
    fclose(file);
    return count;
}

int emailExists(User users[], int count, char email[]) {
    int i;
    for (i = 0; i < count; i++) {
        if (sameText(users[i].email, email)) {
            return 1;
        }
    }
    return 0;
}

int validEmail(char email[]) {
    char *at = strchr(email, '@');
    if (strlen(email) == 0 || strchr(email, ' ') != NULL || strchr(email, '|') != NULL) {
        return 0;
    }
    if (at == NULL || at == email || strchr(at, '.') == NULL) {
        return 0;
    }
    return 1;
}

void registerUser(void) {
    User users[MAX_USER];
    User newUser;
    char genderInput[LINE_SIZE];
    int count;
    FILE *file;

    count = loadUsers(users);
    printLine();
    printf("            DAFTAR AKUN\n");
    printLine();
    printf("(Gunakan akun DEMO. Jangan pakai password asli.)\n");

    if (count >= MAX_USER) {
        printf("Penyimpanan pengguna penuh.\n");
        return;
    }
 
    do {
        readText("Nama     : ", newUser.name, NAME_SIZE);
        if (strlen(newUser.name) == 0 || strchr(newUser.name, '|') != NULL) {
            printf("Nama tidak boleh kosong atau mengandung '|'.\n");
        }
    } while (strlen(newUser.name) == 0 || strchr(newUser.name, '|') != NULL);
    newUser.age = readInt("Umur (1-100) : ", 1, 100);

    while (1) {
        readText("Gender (female/male) : ", genderInput, LINE_SIZE);
        if (strcmp(genderInput, "female") == 0 || strcmp(genderInput, "male") == 0) {
            strcpy(newUser.gender, genderInput);   
            break;
        }
        printf("Gender harus female atau male (huruf kecil semua).\n");
    }
   
    do {
        readText("Email    : ", newUser.email, EMAIL_SIZE);
        if (!validEmail(newUser.email)) {
            printf("Format email tidak valid (contoh: demo@mail.com).\n");
        }
    } while (!validEmail(newUser.email));

    if (emailExists(users, count, newUser.email)) {
        printf("Email sudah terdaftar. Kembali ke menu utama.\n");
        return;
    }

    do {
        readText("Password : ", newUser.password, PASS_SIZE);
        if (strlen(newUser.password) < 4 || strchr(newUser.password, '|') != NULL) {
            printf("Password minimal 4 karakter dan tidak boleh mengandung '|'.\n");
        }
    } while (strlen(newUser.password) < 4 || strchr(newUser.password, '|') != NULL);

    file = fopen("users.txt", "a");
    if (file == NULL) {
        printf("Gagal membuka users.txt.\n");
        return;
    }
    fprintf(file, "%s|%s|%s|%d|%s\n", newUser.name, newUser.email, newUser.password, newUser.age, newUser.gender);
    fclose(file);
    printf("Registrasi berhasil! Kembali ke menu utama.\n");
}

int loginUser(char loggedEmail[]) {
    User users[MAX_USER];
    char email[EMAIL_SIZE];
    char password[PASS_SIZE];
    int count, i, choice;

    count = loadUsers(users);
    printLine();
    printf("               MASUK\n");
    printLine();
    if (count == 0) {
        printf("Belum ada akun terdaftar. Silakan daftar terlebih dahulu.\n");
        return 0;
    }

    while (1) {
        readText("Email    : ", email, EMAIL_SIZE);
        readText("Password : ", password, PASS_SIZE);

        for (i = 0; i < count; i++) {
            if (sameText(users[i].email, email) && strcmp(users[i].password, password) == 0) {
                snprintf(loggedEmail, EMAIL_SIZE, "%s", users[i].email);
                printf("Login berhasil. Selamat datang, %s!\n", users[i].name);
                return 1;
            }
        }
        printf("Email atau password salah.\n");
        printf("1. Coba lagi\n0. Kembali ke menu utama\n");
        choice = readInt("Pilih : ", 0, 1);
        if (choice == 0) {
            return 0;
        }
    }
}

// FILE PROCESSING: RIWAYAT

void saveHistory(char email[], int emotion, int score, int level) {
    FILE *file = fopen("history.txt", "a");
    if (file == NULL) {
        printf("Gagal membuka history.txt.\n");
        return;
    }
    fprintf(file, "%s|%s|%d|%s\n", email, emotionNames[emotion], score, levelNames[level]);
    fclose(file);
    printf("Hasil berhasil disimpan ke riwayat.\n");
}

int loadHistory(char email[], History list[]) {
    FILE *file = fopen("history.txt", "r");
    char line[LINE_SIZE];
    char *fileEmail, *emotion, *score, *intensity;
    int count = 0;

    if (file == NULL) {
        return 0;
    }
    while (count < MAX_HISTORY && fgets(line, sizeof(line), file) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        fileEmail = strtok(line, "|");
        emotion = strtok(NULL, "|");
        score = strtok(NULL, "|");
        intensity = strtok(NULL, "|");
        if (fileEmail == NULL || emotion == NULL || score == NULL || intensity == NULL) {
            continue;
        }
        if (sameText(fileEmail, email)) {
            snprintf(list[count].email, EMAIL_SIZE, "%s", fileEmail);
            snprintf(list[count].emotion, 20, "%s", emotion);
            list[count].score = atoi(score);
            snprintf(list[count].intensity, 10, "%s", intensity);
            count++;
        }
    }
    fclose(file);
    return count;
}

void printHistoryTable(History list[], int count) {
    int i;
    printf("\n%-4s %-15s %-8s %-10s\n", "No", "Emosi", "Skor", "Intensitas");
    printf("------------------------------------------\n");
    for (i = 0; i < count; i++) {
        printf("%-4d %-15s %-8d %-10s\n", i + 1, list[i].emotion, list[i].score, list[i].intensity);
    }
    printf("------------------------------------------\n");
}

void viewHistory(char email[]) {
    History list[MAX_HISTORY];
    int count = loadHistory(email, list);

    printLine();
    printf("         RIWAYAT CHECK-IN\n");
    printLine();
    if (count == 0) {
        printf("Belum ada riwayat.\n");
        return;
    }
    printHistoryTable(list, count);
}

void bubbleSort(History list[], int count, int highToLow) {
    int i, j;
    History temp;

    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count - i - 1; j++) {
            if ((highToLow == 1 && list[j].score < list[j + 1].score) ||
                (highToLow == 0 && list[j].score > list[j + 1].score)) {
                temp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = temp;
            }
        }
    }
}

void sortHistory(char email[]) {
    History list[MAX_HISTORY];
    int count, choice;

    count = loadHistory(email, list);
    printLine();
    printf("         URUTKAN RIWAYAT\n");
    printLine();
    if (count == 0) {
        printf("Belum ada riwayat.\n");
        return;
    }
    printf("1. Tertinggi ke Terendah\n2. Terendah ke Tertinggi\n3. Kembali ke Dashboard\n");
    printLine();
    choice = readInt("Pilih menu : ", 1, 3);
    if (choice == 3) {
        return;
    }
    bubbleSort(list, count, choice == 1);
    printHistoryTable(list, count);
}

int linearSearch(History list[], int count, char keyword[], History found[]) {
    int i, foundCount = 0;
    for (i = 0; i < count; i++) {
        if (sameText(list[i].emotion, keyword)) {
            found[foundCount] = list[i];
            foundCount++;
        }
    }
    return foundCount;
}

void searchHistory(char email[]) {
    History list[MAX_HISTORY];
    History found[MAX_HISTORY];
    char keyword[LINE_SIZE];
    int count, foundCount;

    count = loadHistory(email, list);
    printLine();
    printf("          CARI RIWAYAT\n");
    printLine();
    if (count == 0) {
        printf("Belum ada riwayat.\n");
        return;
    }
    readText("Cari emosi : ", keyword, LINE_SIZE);
    foundCount = linearSearch(list, count, keyword, found);
    if (foundCount == 0) {
        printf("Riwayat tidak ditemukan.\n");
    } else {
        printHistoryTable(found, foundCount);
    }
}

// CHECK-IN

int chooseEmotion(void) {
    int i;
    printLine();
    printf("         PILIH EMOSI ANDA\n");
    printLine();
    for (i = 0; i < 7; i++) {
        printf("%d. %s\n", i + 1, emotionNames[i]);
    }
    printf("0. Kembali ke Dashboard\n");
    printLine();
    return readInt("Pilih emosi : ", 0, 7);
}


int askQuestions(int emotion) {
    int i, answer, total = 0;

    printLine();
    printf("          CHECK-IN EMOSI\n");
    printLine();
    printf("Emosi : %s\n\n", emotionNames[emotion]);
    printf("Skala:\n");
    printf("1 = Sangat Tidak Sesuai / Tidak Dirasakan\n");
    printf("2 = Tidak Sesuai / Jarang Dirasakan\n");
    printf("3 = Cukup Sesuai / Cukup Dirasakan\n");
    printf("4 = Sesuai / Sering Dirasakan\n");
    printf("5 = Sangat Sesuai / Sangat Kuat Dirasakan\n");

    for (i = 0; i < 10; i++) {
        printf("\nPertanyaan %d/10\n%s\n", i + 1, questions[emotion][i]);
        answer = readInt("Jawaban (1-5) : ", 1, 5);
        total = total + answer;
    }
    return total;
}

int getIntensity(int score) {
    if (score <= 23) {
        return 0;
    } else if (score <= 36) {
        return 1;
    } else {
        return 2;
    }
}

void showResult(int emotion, int score, int level) {
    printf("\n");
    printLine();
    printf("          CHECK-IN EMOSI\n");
    printf("             HASIL\n");
    printLine();
    printf("Emosi      : %s\n", emotionNames[emotion]);
    printf("Skor       : %d/50\n", score);
    printf("Intensitas : %s\n", levelNames[level]);
    printLine();
    printf("Catatan: ini hasil kuesioner prototipe,\nbukan diagnosis psikologis.\n");
}

void showComparison(int emotion, int oldScore, int newScore, int oldLevel, int newLevel) {
    int difference = oldScore - newScore;
    if (difference < 0) {
        difference = -difference;
    }
    printf("\n");
    printLine();
    printf("       PERBANDINGAN CHECK-IN\n");
    printLine();
    printf("Emosi                 : %s\n", emotionNames[emotion]);
    printf("Skor Sebelumnya       : %d/50\n", oldScore);
    printf("Skor Sekarang         : %d/50\n", newScore);
    printf("Intensitas Sebelumnya : %s\n", levelNames[oldLevel]);
    printf("Intensitas Sekarang   : %s\n", levelNames[newLevel]);
    printf("Selisih Skor          : %d\n", difference);
    printLine();
    printf("Catatan: perbandingan ini tidak membuktikan\nbahwa sound efektif.\n");
}

void askSaveHistory(char email[], int emotion, int score, int level) {
    int choice;
    printf("\nSimpan hasil ini ke riwayat?\n1. Ya\n2. Tidak\n");
    choice = readInt("Pilih : ", 1, 2);
    if (choice == 1) {
        saveHistory(email, emotion, score, level);
    }
}

// SOUND

void openLink(char url[]) {
    HINSTANCE result = ShellExecuteA(NULL, "open", url, NULL, NULL, SW_SHOWNORMAL);
    if ((INT_PTR)result > 32) {
        printf("Browser berhasil dibuka. Audio diputar di browser.\n");
    } else {
        printf("Gagal membuka browser secara otomatis.\n");
        printf("Silakan buka link berikut secara manual:\n%s\n", url);
    }
}

int soundMenu(int emotion, int level) {
    int i, choice;

    printf("\n");
    printLine();
    printf("         REKOMENDASI SOUND\n");
    printLine();
    printf("Emosi      : %s\n", emotionNames[emotion]);
    printf("Intensitas : %s (%s)\n\n", levelNames[level], hzRange[emotion][level]);
    for (i = 0; i < 3; i++) {
        printf("%d. Sound %s\n   %s\n", i + 1, sounds[emotion][level][i].label, sounds[emotion][level][i].url);
    }
    printf("0. Kembali ke Dashboard\n\n");
    printf("Catatan: sound frekuensi hanya alternatif bantuan\nrelaksasi, bukan terapi medis yang terbukti.\n\n");

    choice = readInt("Pilih sound : ", 0, 3);
    if (choice == 0) {
        return 0;
    }
    printf("\nMembuka Sound %s di browser...\n", sounds[emotion][level][choice - 1].label);
    openLink(sounds[emotion][level][choice - 1].url);
    printLine();
    return choice;
}

int afterSoundMenu(void) {
    printf("\n");
    printLine();
    printf("1. Ulangi Check-in Emosi\n");
    printf("2. Pilih Sound Lain\n");
    printf("3. Kembali ke Dashboard\n");
    printLine();
    return readInt("Pilih menu : ", 1, 3);
}

void emotionalCheckIn(char email[]) {
    int emotion, score, level;
    int newScore, newLevel;
    int soundChoice, choice;
    int saved;

    emotion = chooseEmotion();
    if (emotion == 0) {
        return;
    }
    emotion--;                          

    score = askQuestions(emotion);
    level = getIntensity(score);
    showResult(emotion, score, level);
    saved = 0;                          

    while (1) {
       
        soundChoice = soundMenu(emotion, level);
        if (saved == 0) {
            askSaveHistory(email, emotion, score, level);
            saved = 1;
        }

        if (soundChoice == 0) {
            return;
        }
        choice = afterSoundMenu();
        if (choice == 3) {
            return;
        }
        if (choice == 1) {              
            newScore = askQuestions(emotion);
            newLevel = getIntensity(newScore);
            showComparison(emotion, score, newScore, level, newLevel);
            score = newScore;           
            level = newLevel;
            saved = 0;                  
        }
       
    }
}

void audioLibrary(void) {
    int emotion, level, i;

    emotion = chooseEmotion();
    if (emotion == 0) {
        return;
    }
    emotion--;

    printLine();
    printf("        PILIH INTENSITAS\n");
    printLine();
    printf("Emosi : %s\n", emotionNames[emotion]);
    for (i = 0; i < 3; i++) {
        printf("%d. %s (%s)\n", i + 1, levelNames[i], hzRange[emotion][i]);
    }
    printf("0. Kembali ke Dashboard\n");
    printLine();
    level = readInt("Pilih intensitas : ", 0, 3);
    if (level == 0) {
        return;
    }
    level--;

    while (soundMenu(emotion, level) != 0) {
        
    }
}

// DASHBOARD & MAIN

void viewMyData(char email[]) {
    User users[MAX_USER];
    History list[MAX_HISTORY];
    int userCount, historyCount, i;

    userCount = loadUsers(users);
    printLine();
    printf("              DATA SAYA\n");
    printLine();
    printf("DATA DIRI\n");
    for (i = 0; i < userCount; i++) {
        if (sameText(users[i].email, email)) {
            printf("Nama   : %s\n", users[i].name);
            printf("Email  : %s\n", users[i].email);
            if (users[i].age > 0) {
                printf("Umur   : %d\n", users[i].age);
            } else {
                printf("Umur   : -\n");        
            }
            printf("Gender : %s\n", users[i].gender);
        }
    }

    printf("\nHASIL REGULASI EMOSI\n");
    historyCount = loadHistory(email, list);
    if (historyCount == 0) {
        printf("Belum ada riwayat.\n");
        return;
    }
    printHistoryTable(list, historyCount);
    sortHistory(email);
}

void dashboard(char email[]) {
    int choice;
    do {
        printf("\n");
        printLine();
        printf("             EMOTIOUNZ\n");
        printf("              DASHBOARD\n");
        printLine();
        printf("1. Check-in Emosi\n");
        printf("2. Pustaka Audio\n");
        printf("3. Lihat Data \n");
        printf("4. Cari Riwayat\n");
        printf("5. Keluar Akun\n");
        printLine();
        choice = readInt("Pilih menu : ", 1, 5);

        switch (choice) {
            case 1: emotionalCheckIn(email); break;
            case 2: audioLibrary(); break;
            case 3: viewMyData(email); break;
            case 4: searchHistory(email); break;
            case 5: printf("Anda telah keluar dari akun.\n"); break;
        }
    } while (choice != 5);
}

int main(void) {
    int choice;
    char loggedEmail[EMAIL_SIZE];

    do {
        printf("\n");
        printLine();
        printf("             EMOTIOUNZ\n");
        printf("      Sistem Regulasi Emosi\n");
        printLine();
        printf("1. Daftar\n");
        printf("2. Masuk\n");
        printf("3. Keluar\n");
        printLine();
        choice = readInt("Pilih menu : ", 1, 3);

        switch (choice) {
            case 1:
                registerUser();
                break;
            case 2:
                if (loginUser(loggedEmail) == 1) {
                    dashboard(loggedEmail);
                }
                break;
            case 3:
                printf("Terima kasih telah menggunakan EMOTIOUNZ.\n");
                break;
        }
    } while (choice != 3);

    return 0;
}

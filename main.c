#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    char nama[50];
    int jumlah;
    char satuan[10];
    float emisiPerUnit;
    int klasifikasiDampak;
}strukturDataAktivitas;

// MODUL UNTUK MAIN MENU
void menuOption(){
    printf("Menu utama : \n");
    printf("1. Tambah data aktivitas\n");
    printf("2. Tampilkan data aktivitas\n");
    printf("3. Visualisasi data aktivitas\n");
    printf("4. Keluar\n");
    printf("--------------------------------------------\n");
}

void header(){
    printf("\n");
    printf("============================================\n");
    printf("***   Penyimpanan Data Aktivitas Emisi   ***\n");
    printf("============================================\n");
}

int inputDenganValidasi(){
    int value;
    printf("Pilih menu (1-4) : ");
    scanf("%d", &value);
    while(value < 1 || value > 4){
        system("cls");
        header();
        menuOption();
        printf("Input tidak valid. Silakan masukkan angka antara 1-4 : ");
        scanf("%d", &value);
    }
    return value;
}

// MODUL UNTUK TAMBAH AKTIVITAS
void inputAktivitas(strukturDataAktivitas aktivitas[], int nomorAktivitas){
    printf("\n");
    printf("Aktivitas ke-%d\n", nomorAktivitas + 1);
    printf("Nama Aktivitas : ");
    scanf("%s", (aktivitas)[nomorAktivitas].nama);

    printf("Jumlah (Intensitas) : ");
    scanf("%d", &(aktivitas)[nomorAktivitas].jumlah);

    printf("Satuan (contoh: km, liter, kg) : ");
    scanf("%s", (aktivitas)[nomorAktivitas].satuan);

    printf("Emisi per Unit (dalam kg CO2e) : ");
    scanf("%f", &(aktivitas)[nomorAktivitas].emisiPerUnit);

    int indikasi;
    if((aktivitas)[nomorAktivitas].emisiPerUnit * (aktivitas)[nomorAktivitas].jumlah <= 10.0){
        indikasi = 1;
    } else if((aktivitas)[nomorAktivitas].emisiPerUnit * (aktivitas)[nomorAktivitas].jumlah > 10.0 && (aktivitas)[nomorAktivitas].emisiPerUnit * (aktivitas)[nomorAktivitas].jumlah <= 100.0){
        indikasi = 2;
    } else {
        indikasi = 3;
    }
    (aktivitas)[nomorAktivitas].klasifikasiDampak = indikasi;

    printf("\n");
    printf("-------------------------------------------\n");
}

void tampilanTambahAktivitas(strukturDataAktivitas aktivitas[] ,int *jumlahData){
    printf("\n");
    printf("============================================\n");
    printf("***   Tambahkan Aktivitas Emisi Anda   ***\n");
    printf("============================================\n");
    printf("\n");
    printf("Masukkan 0 jika ingin kembali ke menu utama!\n");
    printf("\n");
    printf("Jumlah Data : ");
    scanf("%d", jumlahData);

    if(*jumlahData <= 0){
        return;
    }

    for(int i = 0; i < *jumlahData; i++){
        inputAktivitas(aktivitas, i);
    }

    simpanData(aktivitas, *jumlahData);
    printf("\n");
    printf("Data aktivitas berhasil ditambahkan!\n");
    printf("Tekan ENTER untuk kembali...");
    getchar();
    getchar();
}

// MODUL UNTUK MENGHITUNG TOTAL EMISI
float hitungTotalEmisi(strukturDataAktivitas aktivitas[], int jumlahData){
    float totalEmisi = 0.0;
    if(jumlahData < 0){
        return totalEmisi;
    } else{
        for(int i = 0; i < jumlahData; i++){
            totalEmisi += aktivitas[i].jumlah * aktivitas[i].emisiPerUnit;
        }
        return totalEmisi;
    }
}

void tampilAktivitasDariFile() {
    system("cls");
    printf("======================================================================================================\n");
    printf("                                    TABEL DATA AKTIVITAS                      \n");
    printf("======================================================================================================\n");
    printf("%-3s | %-20s | %-8s | %-10s | %-14s | %-20s | %-11s\n",
        "No", "Nama Aktivitas", "Jumlah", "Satuan", "Emisi/Unit", "Total (kg CO2e)", "Dampak");
    printf("------------------------------------------------------------------------------------------------------\n");

    FILE *file = fopen("rekapAktivitasEmisi.txt", "r");
    if (file == NULL) {
        printf("\nBelum ada file data atau file tidak ditemukan!\n");
        printf("Tekan ENTER untuk kembali...");
        getchar(); getchar();
        return;
    }

    strukturDataAktivitas temp;
    int no = 1;

    // Membaca data baris demi baris
    while (fscanf(file, "%s %d %s %f %*f %d",
                temp.nama,
                &temp.jumlah,
                temp.satuan,
                &temp.emisiPerUnit,
                &temp.klasifikasiDampak) == 5)
    {
        float total = temp.jumlah * temp.emisiPerUnit;
        printf("%-3d | %-20s | %-8d | %-10s | %-14.2f | %-20.2f | %-11s\n",
            no++,
            temp.nama,
            temp.jumlah,
            temp.satuan,
            temp.emisiPerUnit,
            total,
            (temp.klasifikasiDampak == 1) ? "Rendah" :
            (temp.klasifikasiDampak == 2) ? "Sedang" : "Tinggi");
    }

    fclose(file);

    printf("======================================================================================================\n");
    printf("\nTekan ENTER untuk kembali...");
    getchar(); getchar();
}


// MODUL UNTUK VISUALISASI DATA
void visualisasiData(strukturDataAktivitas aktivitas[], int jumlahData, float pembagi){
    system("cls");
    printf("============================================\n");
    printf("***   Visualisasi Data Emisi Aktivitas   ***\n");
    printf("============================================\n");
    printf("\n");

    FILE *file = fopen("rekapAktivitasEmisi.txt", "r");
    if (file == NULL) {
        printf("\nBelum ada file data atau file tidak ditemukan!\n");
        printf("Tekan ENTER untuk kembali...");
        getchar(); getchar();
        return;
    }

    strukturDataAktivitas temp;

    while (fscanf(file, "%s %d %s %f %*f %d",
                temp.nama,
                &temp.jumlah,
                temp.satuan,
                &temp.emisiPerUnit,
                &temp.klasifikasiDampak) == 5)
    {
        float totalEmisi = temp.jumlah * temp.emisiPerUnit;
        int jumlahBintang = (int)(totalEmisi / pembagi);
        printf("%-20s | ", temp.nama);
        for (int j = 0; j < jumlahBintang; j++) {
                        printf("*");
        }
        printf(" (%.2f kg CO2e)\n", totalEmisi);
    }

    printf("\nTekan ENTER untuk kembali...");
    getchar();
    getchar();
}

//MODUL UNTUK SIMPAN DATA
void simpanData(strukturDataAktivitas aktivitas[], int jumlahData) {
    if(jumlahData == 0){
        printf("Belum ada data aktivitas yang dapat disimpan!\n\n");
    } else {
        FILE *file = fopen("rekapAktivitasEmisi.txt", "a");
        if (file == NULL) {
            printf("Gagal membuat file!\n");
            return;
        }

        for (int i = 0; i < jumlahData; i++) {
            fprintf(file, "%s %d %s %.2f %.2f %d\n",
                aktivitas[i].nama,
                aktivitas[i].jumlah,
                aktivitas[i].satuan,
                aktivitas[i].emisiPerUnit,
                aktivitas[i].jumlah * aktivitas[i].emisiPerUnit,
                aktivitas[i].klasifikasiDampak
            );
        }

        fclose(file);
    }
}

// MODUL UNTUK KELUAR PROGRAM
void keluarProgram(){
    char konfirmasi;
    system("cls");
    header();
    printf("\n");
    printf("Anda yakin ingin keluar dari program? (y/n) : ");
    scanf(" %c", &konfirmasi);

    while(konfirmasi != 'y' && konfirmasi != 'Y' && konfirmasi != 'n' && konfirmasi != 'N'){
        system("cls");
        header();
        printf("\n");
        printf("Input tidak valid. Silakan masukkan 'y' untuk ya atau 'n' untuk tidak : ");
        scanf(" %c", &konfirmasi);
    }

    if(konfirmasi == 'n' || konfirmasi == 'N'){
        return;
    } else if(konfirmasi == 'y' || konfirmasi == 'Y'){
        system("cls");
        header();
        printf("\n");
        printf("ANDA TELAH KELUAR DARI PROGRAM !\n");
        printf("TERIMA KASIH TELAH MENGGUNAKAN PROGRAM INI !\n");
        printf("\n");
        exit(0);
    }
}

int main(){
    int pilihanMenu;
    int jumlahData = 0;
    strukturDataAktivitas aktivitas[100];

    while(1){
        system("cls");
        header();
        menuOption();
        pilihanMenu = inputDenganValidasi();
        switch (pilihanMenu)
        {
        case 1:
            system("cls");
            tampilanTambahAktivitas(aktivitas, &jumlahData);
            break;
        case 2:
            tampilAktivitasDariFile();
            break;
        case 3:
            visualisasiData(aktivitas, jumlahData, 2.0);
            break;
        case 4:
            keluarProgram();
            break;
        }
    }

    return 0;
}
#include <iostream> 
#include <fstream>
#include <ctime>
#include <conio.h>


using namespace std;


struct Rekening 
{
    string namaPemilik;
	string nomorRekening;
    int saldo;
    string pin;
};

Rekening dataRekening[10] = 
{
    {"ARI", "111666", 1000000, "123465"},
    {"BUDI", "121626", 5000000, "616289"},
    {"CINDY", "123716", 600000, "711197"},
    {"DANI", "613244", 50000, "853178"},
    {"EDO", "715643", 150000, "312465"},
    {"FARAH", "715690", 1750000, "600890"},
    {"GUNTUR", "413224", 5000000, "808088"},
    {"HANIF", "415672", 2500000, "111011"},
    {"IRFAN", "818563", 650000, "007690"},
    {"JEREMY", "116588", 150000, "144150"}
};

int cek_rekening()
{
	bool coba_rekening = false;
	int indexRekening = -1;
	string inputNomorRekening;
	while(coba_rekening==false)
	{
		system("cls");
	    cout << "		   MASUKKAN NOMOR REKENING ANDA "<<endl;
		cout<<"		---------------------------------"<<endl;
		cout<< "		    ENTER YOUR ACCOUNT NUMBER \n\n\n\n"<<"			     ";
	    getline (cin, inputNomorRekening);
	    for (int i = 0; i < 10; i++) 
		{
	        if (dataRekening[i].nomorRekening == inputNomorRekening) 
			{
	        	coba_rekening = true;
	            indexRekening = i;
	            return indexRekening;
	        }
	    }
	    if(coba_rekening==false)
	    {
	    	cout<<"\n\n\n\n	NOMOR REKENING ANDA TIDAK TERDAFTAR. SILAKAN ULANGI.";
	    	cout<<endl<<"	----------------------------------------------------";
			cout<<endl<<"	YOUR ACCOUNT NUMBER IS NOT REGISTERED. PLEASE REPEAT."<<endl<<endl;
	    	system("pause");
		}
	}
	
}

bool cek_sandi(int pemilik)
{
	string inputPin;
	int totalCoba=0;
	int hide;
	bool loginBerhasil = false;
	while(totalCoba<3)
	{
		system("cls");
		cout << "		    MASUKKAN PIN ATM ANDA		 \n\n\n\n\n\n"<<"			   ";
		hide = getch();
		while (hide != 13) 
		{
        	if (hide == 8) 
			{
            	if (!inputPin.empty()) 
				{
                	inputPin.resize(inputPin.size() - 1);
                	cout << "\b \b";
            	}
			} 
			else 
			{
            	inputPin += hide;
            	cout << "*";
        	}
        	hide = getch();
    	}
	    if (dataRekening[pemilik].pin == inputPin) 
		{
			cout<<"\n\n\n\n\n		     SELAMAT DATANG, "<<dataRekening[pemilik].namaPemilik<<"."<<endl;
			loginBerhasil=true;
			system("pause");
            return 1;
        } 
		else 
		{
			inputPin.clear();
            totalCoba++;
            if(3-totalCoba!=0)
            {
            	cout << "\n\n\n\n\n	   		  PIN SALAH. \n	       PERCOBAAN ANDA SISA "<<3-totalCoba<<" KALI LAGI."<<endl;
            	system("pause");
			}
        } 
	}
	cout << "\n\n\n\n	   ANDA TELAH SALAH MEMASUKKAN PIN 3 KALI. \n		    KARTU ANDA DIBLOKIR.\n";
    return 0;    
}

void cetak_tarik_saldo(int pemilik) 
{
	
	ofstream file("struk_cetak_tarik_saldo.txt");
	file<<"===================== ATM BERSAMA ====================="<<endl;
	file<<"TANGGAL: "<<__DATE__<<"			"<<"WAKTU: "<<__TIME__<<endl;
	file<<"NAMA		: "<<dataRekening[pemilik].namaPemilik<<endl;
	file<<"NO. REKENING	: "<<dataRekening[pemilik].nomorRekening<<endl;
	file<<"SISA SALDO	: "<<dataRekening[pemilik].saldo<<endl<<endl;
	file<<"		SIMPAN TANDA TERIMA INI"<<endl;
	file<<"	    SEBAGAI BUKTI TRANSAKSI YANG SAH"<<endl;
	file<<"		      MADE BY MIO		"<<endl;
	system("START /MIN NOTEPAD struk_cetak_tarik_saldo.txt");
}

void cetak_transfer_saldo(int pemilik, int nominal, int tujuan) 
{
	ofstream file("struk_cetak_transfer_saldo.txt");
	file<<"===================== ATM BERSAMA ====================="<<endl;
	file<<"TANGGAL: "<<__DATE__<<"			"<<"WAKTU: "<<__TIME__<<endl;
	file<<"NAMA PENGIRIM	 : "<<dataRekening[pemilik].namaPemilik<<endl;
	file<<"NO REK PENGIRIM  : "<<dataRekening[pemilik].nomorRekening<<endl;
	file<<"NAMA PENERIMA	 : "<<dataRekening[tujuan].namaPemilik<<endl;
	file<<"NO REK PENERIMA  : "<<dataRekening[tujuan].nomorRekening<<endl;
	file<<"TRANSFER	 : "<<"Rp"<<nominal<<endl;
	file<<"SISA SALDO	 : "<<"Rp"<<dataRekening[pemilik].saldo<<endl;
	file<<"		SIMPAN TANDA TERIMA INI"<<endl;
	file<<"	   SEBAGAI BUKTI TRANSAKSI YANG SAH"<<endl;
	file<<"		      MADE BY MIO		"<<endl;
	system("START /MIN NOTEPAD struk_cetak_transfer_saldo.txt");
}

void hitung_tarik_saldo(int pemilik, int nominal) 
{
	char pilihanCetak;
	if(dataRekening[pemilik].saldo<nominal)
		{
			cout<<"		MAAF, SALDO ANDA KURANG."<<endl;
			system("pause");
		}
		else
		{
			dataRekening[pemilik].saldo-=nominal;
			cout<<"\n   ANDA TELAH BERHASIL MENARIK UANG SEBESAR RP"<<nominal<<endl;
			cout<<"		SISA SALDO ANDA: RP"<<dataRekening[pemilik].saldo<<endl;
			cout<<"\n   APAKAH ANDA INGIN MENCETAK STRUK INI? <y/n>	: ";
			cin>>pilihanCetak;
			cin.ignore();
			if(pilihanCetak=='y')
			{
	    		cetak_tarik_saldo(pemilik);
			}
			system("pause");
		}
}

void tarik_saldo(int pemilik)
{
	int pilihan_tarik, nominal;
	cout<<"	PILIHAN NOMINAL PENARIKAN TUNAI: "<<endl<<endl;
	cout<<" 1. Rp100.000			4. Rp500.000"<<endl<<endl;
	cout<<" 2. Rp200.000			5. Rp1.000.000"<<endl<<endl;
	cout<<" 3. Rp300.000			6. NOMINAL LAIN"<<endl<<endl;
	cout<<"\n\n     		      INPUT ANGKA 0 \n	     UNTUK MEMBATALKAN TRANSAKSI\n\n\n";
	cout << endl<<"	MASUKKAN PILIHAN PENARIKAN TUNAI: ";
	cin>>pilihan_tarik;
	cin.ignore();
	switch(pilihan_tarik)
	{
		case 1:
		hitung_tarik_saldo(pemilik, 100000);
		break;
		case 2:
		hitung_tarik_saldo(pemilik, 200000);
		break;
		case 3:
		hitung_tarik_saldo(pemilik, 300000);
		break;
		case 4:
		hitung_tarik_saldo(pemilik, 500000);
		break;
		case 5:
		hitung_tarik_saldo(pemilik, 1000000);
		break;				
		case 6:
		system("cls");
		cout<<"		NOMINAL PENARIKAN UANG TUNAI"<<endl<<"		  HARUS KELIPATAN RP50.000"<<endl<<"		   MAKSIMAL RP2.500.000";
		cout<<"\n\n\n\n\n\n	    MASUKKAN JUMLAH PENARIKAN TUNAI: ";
		cin>>nominal;
		cin.ignore();
		if(nominal>=50000 && nominal<=2500000 && nominal%50000==0)
		{
			hitung_tarik_saldo(pemilik, nominal);
		}
		else
		{
			cout<<"	     MAAF, TRANSAKSI TIDAK DAPAT DIPROSES."<<endl;
			system("pause");
		}
		break;
		case 0:
		return;
	}
}

void transfer_saldo(int pemilik) 
{
	char pilihanCetak;
	string no_rek_terima;
	int pilihan_transfer;
	int nominal;
	int tujuan=-1;
	bool rekening_valid=0;
	while(rekening_valid==0)
	{
		tujuan = -1;
		cout<<"		 MASUKKAN NOMOR REKENING "<<endl<<"		YANG INGIN ANDA TRANSFER: \n\n";
		cout<<"     		      INPUT ANGKA 0 \n	     UNTUK MEMBATALKAN TRANSAKSI\n\n\n"<<"			";
		getline(cin, no_rek_terima);
		if(no_rek_terima=="0")
		{
			return;
		}
		for (int i = 0; i < 10; i++) 
		{
            if (no_rek_terima == dataRekening[i].nomorRekening) 
			{
				tujuan = i;
            	if(no_rek_terima == dataRekening[pemilik].nomorRekening)
            	{
            		cout<<"\n\n\n	    ANDA TIDAK BISA TRANSFER SALDO \n	      KE REKENING ANDA SENDIRI. \n	     	   SILAKAN ULANGI."<<endl;
            		system("pause");
            		system("cls");
				}
				else
				{
					rekening_valid = true;
					break;
				}
			}
		}
		if(rekening_valid==0 && tujuan==-1)
		{
			cout<<"\n\n\n	     NOMOR REKENING TIDAK TERDAFTAR. \n		    SILAKAN ULANGI."<<endl;
			system("pause");
            system("cls");
		}
	}
	system("cls");
	cout<<"		REKENING YANG TERDAFTAR ATAS NAMA: "<<endl<<endl;
	cout<<"		NAMA		: "<<dataRekening[tujuan].namaPemilik<<endl<<endl;
	cout<<"		NOMOR REKENING	: "<<dataRekening[tujuan].nomorRekening<<endl<<endl;
	cout<<"	   MASUKKAN NOMINAL TRANSFER: RP";
	cin>>nominal;
	cin.ignore();
	if(nominal==0)
	{
		return;
	}
	if(dataRekening[pemilik].saldo<nominal)
	{
		cout<<"\n\n\n	MAAF, SALDO ANDA KURANG. TRANSAKSI DIBATALKAN."<<endl;
		system("pause");
	}
	else
	{
		dataRekening[pemilik].saldo-=nominal;
		dataRekening[tujuan].saldo+=nominal;
		cout<<"	\n\n\n		   ANDA TELAH BERHASIL \n	   MENTRANSFER SEBESAR RP"<<nominal<<" KE "<<dataRekening[tujuan].namaPemilik<<endl;
		cout<<"		 SALDO TERSISA: RP"<<dataRekening[pemilik].saldo<<endl;
		cout<<"   APAKAH ANDA INGIN MENCETAK STRUK INI? <y/n>	: ";
		cin>>pilihanCetak;
		cin.ignore();
		if(pilihanCetak=='y')
		{
		    cetak_transfer_saldo(pemilik, nominal, tujuan);
		}
	}
	
}

bool cek_sandi_eng(int pemilik)
{
	string inputPin;
	int totalCoba=0;
	int hide;
	bool loginBerhasil = false;
	while(totalCoba<3)
	{
		system("cls");
		cout << "			ENTER YOUR ATM PIN		 \n\n\n\n\n\n"<<"			      ";
		hide = getch();
		while (hide != 13) 
		{
        	if (hide == 8) 
			{
            	if (!inputPin.empty()) 
				{
                	inputPin.resize(inputPin.size() - 1);
                	cout << "\b \b";
            	}
			} 
			else 
			{
            	inputPin += hide;
            	cout << "*";
        	}
        	hide = getch();
    	}
	    if (dataRekening[pemilik].pin == inputPin) 
		{
			cout<<"\n\n\n\n\n			   WELCOME, "<<dataRekening[pemilik].namaPemilik<<"."<<endl;
			loginBerhasil=true;
			system("pause");
            return 1;
        } 
		else 
		{
			inputPin.clear();
            totalCoba++;
            if(3-totalCoba!=0)
            {
	            cout << "\n\n\n\n\n			    WRONG PIN. \n		YOU HAVE "<<3-totalCoba<<" MORE TRIALS REMAINING."<<endl;
	            system("pause");
        	}
        }
	}
	cout << "\n\n\n\n\n	    YOU HAVE ENTERED YOUR PIN WRONGLY 3 TIMES. \n		     YOUR CARD IS BLOCKED.\n";
    return 0;    
}

void cetak_tarik_saldo_eng(int pemilik)
{
	
	ofstream file("struk_cetak_tarik_saldo.txt");
	file<<"===================== ATM BERSAMA ====================="<<endl;
	file<<"DATE: "<<__DATE__<<"			"<<"TIME: "<<__TIME__<<endl;
	file<<"NAME			: "<<dataRekening[pemilik].namaPemilik<<endl;
	file<<"ACCOUNT NUMBER		: "<<dataRekening[pemilik].nomorRekening<<endl;
	file<<"THE REMAINING BALANCE	: IDR"<<dataRekening[pemilik].saldo<<endl<<endl;
	file<<"		   SAVE THIS RECEIPT"<<endl;
	file<<"	    AS PROOF OF A VALID TRANSACTION"<<endl;
		file<<"		      MADE BY MIO		"<<endl;
	system("START /MIN NOTEPAD struk_cetak_tarik_saldo.txt");
}

void cetak_transfer_saldo_eng(int pemilik, int nominal, int tujuan)
{
	ofstream file("struk_cetak_transfer_saldo.txt");
	file<<"===================== ATM BERSAMA ====================="<<endl;
	file<<"DATE: "<<__DATE__<<"			"<<"TIME: "<<__TIME__<<endl;
	file<<"SENDER'S NAME	 	  : "<<dataRekening[pemilik].namaPemilik<<endl;
	file<<"SENDER'S ACCOUNT NUMB 	  : "<<dataRekening[pemilik].nomorRekening<<endl;
	file<<"RECIPIENT'S NAME	  : "<<dataRekening[tujuan].namaPemilik<<endl;
	file<<"RECIPIENT'S ACCOUNT NUMB  : "<<dataRekening[tujuan].nomorRekening<<endl;
	file<<"TRANSFER	 	  : "<<"IDR"<<nominal<<endl;
	file<<"THE REMAINING BALANCE	  : "<<"IDR"<<dataRekening[pemilik].saldo<<endl;
	file<<"		   SAVE THIS RECEIPT"<<endl;
	file<<"	   AS PROOF OF A VALID TRANSACTION"<<endl;
		file<<"		      MADE BY MIO		"<<endl;
	system("START /MIN NOTEPAD struk_cetak_transfer_saldo.txt");
}

void hitung_tarik_saldo_eng(int pemilik, int nominal)
{
	char pilihanCetak;
	if(dataRekening[pemilik].saldo<nominal)
		{
			cout<<"	SORRY, YOUR BALANCE IS NOT ENOUGH."<<endl;
			system("pause");
		}
		else
		{
			dataRekening[pemilik].saldo-=nominal;
			cout<<"\n\n\n    YOU HAVE SUCCESSFULLY WITHDRAWAL OF IDR"<<nominal<<endl;
			cout<<"	YOUR REMAINING BALANCE: "<<dataRekening[pemilik].saldo<<endl;
			cout<<"\n\n    DO YOU WANT TO PRINT THIS RECEIPT? <y/n>	: ";
			cin>>pilihanCetak;
			cin.ignore();
			if(pilihanCetak=='y')
			{
	    		cetak_tarik_saldo_eng(pemilik);
			}
			system("pause");
		}
}

void tarik_saldo_eng(int pemilik)
{
	int pilihan_tarik;
	int nominal;
	cout<<"	CASH WITHDRAWAL NOMINAL OPTIONS: "<<endl<<endl;
	cout<<" 1. IDR100.000			4. IDR500.000"<<endl<<endl;
	cout<<" 2. IDR200.000			5. IDR1.000.000"<<endl<<endl;
	cout<<" 3. IDR300.000			6. ANOTHER NOMINAL"<<endl<<endl;
	cout << endl<<"	ENTER CASH WITHDRAWAL OPTION: ";
	cin>>pilihan_tarik;
	cin.ignore();
	switch(pilihan_tarik)
	{
		case 1:
		hitung_tarik_saldo_eng(pemilik, 100000);
		break;
		case 2:
		hitung_tarik_saldo_eng(pemilik, 200000);
		break;
		case 3:
		hitung_tarik_saldo_eng(pemilik, 300000);
		break;
		case 4:
		hitung_tarik_saldo_eng(pemilik, 500000);
		break;
		case 5:
		hitung_tarik_saldo_eng(pemilik, 1000000);
		break;				
		case 6:
		system("cls");
		cout<<"		CASH WITHDRAWAL NOMINAL"<<endl<<"		  MUST BE A MULTIPLE OF IDR50,000"<<endl<<"		   MAXIMUM IDR 2,500,000";
		cout<<endl<<"ENTER THE AMOUNT OF CASH WITHDRAWAL YOU WANT: ";
		cin>>nominal;
		cin.ignore();
		if(nominal>=50000 && nominal<=2500000 && nominal%50000==0)
		{
			hitung_tarik_saldo_eng(pemilik, nominal);
		}
		else
		{
			cout<<"		SORRY, THE TRANSACTION CANNOT BE PROCESSED."<<endl;
		}
		break;
		case 0:
		return;	
			
	}
}

void transfer_saldo_eng(int pemilik)
{
	char pilihanCetak;
	string no_rek_terima;
	int pilihan_transfer, nominal;
	int tujuan=-1;
	bool rekening_valid=0;
	while(rekening_valid==0)
	{
		tujuan = -1;
		cout<<"		 ENTER THE ACCOUNT NUMBER "<<endl<<"		   YOU WANT TO TRANSFER: "<<endl<<endl<<endl<<"			";
		getline(cin, no_rek_terima);
		if(no_rek_terima=="0")
		{
			return;
		}
		for (int i = 0; i < 10; i++) 
		{
            if (no_rek_terima == dataRekening[i].nomorRekening) 
			{
            	if(no_rek_terima == dataRekening[pemilik].nomorRekening)
            	{
            		tujuan = i;
            		cout<<"	YOU CANNOT TRANSFER THE BALANCE TO YOUR OWN ACCOUNT. PLEASE REPEAT."<<endl;
            		system("pause");
            		system("cls");
				}
				else
				{
					tujuan = i;
					rekening_valid = true;
					break;
				}
			}
		}
		if(rekening_valid==0 && tujuan==-1)
		{
			cout<<"	ACCOUNT NUMBER IS NOT REGISTERED WITH THIS BANK. PLEASE REPEAT."<<endl;
			system("pause");
            system("cls");
		}
	}
	system("cls");
	cout<<"		ACCOUNT REGISTERED IN THE NAME OF:: "<<endl<<endl;
	cout<<"		NAME		: "<<dataRekening[tujuan].namaPemilik<<endl<<endl;
	cout<<"		ACCOUNT NUMBER	: "<<dataRekening[tujuan].nomorRekening<<endl<<endl;
	cout<<"		ENTER THE NOMINAL YOU WANT TO TRANSFER: IDR";
	cin>>nominal;
	cin.ignore();
	if(nominal==0)
	{
		return;
	}
	if(dataRekening[pemilik].saldo<nominal)
	{
		cout<<"		SORRY, YOUR BALANCE IS LOW. TRANSACTION CANCELED."<<endl;
		system("pause");
	}
	else
	{
		dataRekening[pemilik].saldo-=nominal;
		dataRekening[tujuan].saldo+=nominal;
		cout<<"		YOU HAVE SUCCESSFULLY TRANSFERRED IDR"<<nominal<<" TO "<<dataRekening[tujuan].namaPemilik<<endl;
		cout<<"		REMAINING BALANCE: "<<dataRekening[pemilik].saldo<<endl;
		cout<<"		DO YOU WANT TO PRINT THIS RECEIPT? <y/t>	: ";
		cin>>pilihanCetak;
		cin.ignore();
		if(pilihanCetak=='y')
		{
		    cetak_transfer_saldo_eng(pemilik, nominal, tujuan);
		}
	}
}

int main ()
{
	//Gandi 483-494
	//Rezky 495-584
	system("color 1F");
	int pilih_bahasa, tujuan;
	string inputPin;
	int pilihanTransaksi, nominal;
	char keluar;
	int pemilik = cek_rekening();
	system("cls");
	cout<<"			PILIH BAHASA		"<<endl;
	cout<<"		---------------------------"<<endl;
	cout<<"	 	     LANGUAGE REFERENCE \n\n\n\n";
	cout<<"						1. INDONESIA "<<endl<<endl;
	cout<<"						2. ENGLISH \n\n\n"<<endl<<endl;
	cout<<"		MASUKKAN PILIHAN BAHASA	: ";
	cin>>pilih_bahasa;
	cin.ignore();
	if(pilih_bahasa==1)
	{
		while(keluar!='t'&&pilihanTransaksi!=4)
		{
			system("cls");
			bool login = cek_sandi(pemilik);
			if(login==1)
			{
				system("cls");
			    cout << "		PILIH TRANSAKSI:"<<endl<<endl;
			    cout << "1. INFO SALDO"<<endl<<endl;
			    cout << "2. TARIK TUNAI"<<endl<<endl;
			    cout << "3. TRANSFER"<<endl<<endl;
			    cout << "4. KELUAR"<<endl<<endl;
			    cout << "		MASUKKAN PILIHAN: ";
			    cin >> pilihanTransaksi;
				cin.ignore();
			    switch (pilihanTransaksi) 
				{
			        case 1:
			            system("cls");
			            cout <<endl<<endl<<endl<<endl<<endl<< "		  SALDO ANDA SAAT INI: Rp" << dataRekening[pemilik].saldo <<endl<<endl<<endl;
			            cout<<endl<<"	APAKAH ANDA AKAN MELAKUKAN TRANSAKSI LAIN? <y/t>: ";
			            cin>>keluar;
			            cin.ignore();
			            if(keluar=='t')
			            {
			            	cout<<"\n\n\n\n		 ANDA TELAH KELUAR DARI PROGRAM. \n	   TERIMA KASIH TELAH MENGGUNAKAN LAYANAN KAMI.";
						}
			            break;
			        case 2:
			            system("cls");
			            tarik_saldo(pemilik);
			            system("cls");
						cout<<"\n\n\n\n\n\n	APAKAH ANDA AKAN MELAKUKAN TRANSAKSI LAIN? <y/t>: ";
			            cin>>keluar;
			            cin.ignore();
			            if(keluar=='t')
			            {
			            	cout<<"\n\n\n\n		 ANDA TELAH KELUAR DARI PROGRAM. \n	   TERIMA KASIH TELAH MENGGUNAKAN LAYANAN KAMI.";
						}
			            break;
			        case 3:
			            system("cls");
						transfer_saldo(pemilik);
						system("cls");
						cout<<"\n\n\n\n\n\n	APAKAH ANDA AKAN MELAKUKAN TRANSAKSI LAIN? <y/t>: ";
			            cin>>keluar;
			            cin.ignore();
			            if(keluar=='t')
			            {
			            	cout<<"\n\n\n\n		 ANDA TELAH KELUAR DARI PROGRAM. \n	   TERIMA KASIH TELAH MENGGUNAKAN LAYANAN KAMI.";
						}
			            break;
			        case 4:
			            cout<<"\n\n\n\n		 ANDA TELAH KELUAR DARI PROGRAM. \n	   TERIMA KASIH TELAH MENGGUNAKAN LAYANAN KAMI.";
			            break;
			        default:
			            cout << "PILIHAN TIDAK VALID.\n";
			            system("pause");
			    }
			}
			else
			{
				return 0;
			}
		}
	}
	else
	{
		while(keluar!='t'&&pilihanTransaksi!=4)
		{
			system("cls");
			bool login = cek_sandi_eng(pemilik);
			if(login==1)
			{
				system("cls");
			    cout << "		SELECT TRANSACTION:"<<endl<<endl;
			    cout << "1. BALANCE INFO"<<endl<<endl;
			    cout << "2. CASH WITHDRAWAL"<<endl<<endl;
			    cout << "3. TRANSFER"<<endl<<endl;
			    cout << "4. EXIT"<<endl<<endl;
			    cout << "		ENTER OPTIONS: ";
			    cin >> pilihanTransaksi;
				cin.ignore();
			    switch (pilihanTransaksi) 
				{
			        case 1:
			            system("cls");
			            cout <<endl<<endl<<endl<<endl<<endl<< "		  YOUR CURRENT BALANCE: IDR" << dataRekening[pemilik].saldo <<endl<<endl<<endl;
						cout<<endl<<"\n\n\n\n\n\n	WILL YOU MAKE ANOTHER TRANSACTION? <y/t>: ";
			            cin>>keluar;
			            if(keluar=='t')
			            {
			            	cout<<"\n\n\n\n		 YOU HAVE EXIT THE PROGRAM. \n	   THANK YOU FOR USING OUR SERVICES.";
						}
			            break;
			        case 2:
			            system("cls");
			            tarik_saldo_eng(pemilik);
			            system("cls");
						cout<<endl<<"\n\n\n\n\n\n	WILL YOU MAKE ANOTHER TRANSACTION? <y/t>: ";
			            cin>>keluar;
			            if(keluar=='t')
			            {
			            	cout<<"\n\n\n\n		 YOU HAVE EXIT THE PROGRAM. \n	   THANK YOU FOR USING OUR SERVICES.";
						}
			            break;
			        case 3:
			            system("cls");
						transfer_saldo_eng(pemilik);
						system("cls");
						cout<<endl<<"\n\n\n\n\n\n	WILL YOU MAKE ANOTHER TRANSACTION? <y/t>: ";
			            cin>>keluar;
			            if(keluar=='t')
			            {
			            	cout<<"\n\n\n\n		 YOU HAVE EXIT THE PROGRAM. \n	   THANK YOU FOR USING OUR SERVICES.";
						}
			            break;
			        case 4:
			           	cout<<"YOU HAVE EXIT THE PROGRAM. THANK YOU FOR USING OUR SERVICES.";
			            break;
			        default:
			            cout << "INVALID OPTION.\n";
			            system("pause");
			    }
			}
			else
			{
				return 0;
			}
		}
	}
}


///////////////////////////////////////////////////////////////////////////////
//                                                                           //
///////////////////////////////////////////////////////////////////////////////
//************************ LCD MODÜL BAÐLANTILARI *****************************
#define LCD_RS_PIN      PIN_D0
#define LCD_RW_PIN      PIN_D1
#define LCD_ENABLE_PIN  PIN_D2
#define LCD_DATA4       PIN_D3
#define LCD_DATA5       PIN_D4
#define LCD_DATA6       PIN_D5
#define LCD_DATA7       PIN_D6
//*********************** LCD MODÜL BAÐLANTILARININ SONU **********************
 
//*********************** SD CARD MODÜL BAÐLANTILARI **************************
#define MMCSD_PIN_SELECT  PIN_B0
#define MMCSD_PIN_SCK     PIN_B1
#define MMCSD_PIN_MOSI    PIN_B2
#define MMCSD_PIN_MISO    PIN_B3
//**************** SD CARD MODÜL BAÐLANTILARININ SONU *************************

//************************ MÝCROCONTROLLER AYARLARI *************************** 
#include <18F4550.h>
#device PASS_STRINGS = IN_RAM
#fuses HS, NOLVP, NOWDT, NOPROTECT, NOMCLR ,CPUDIV1
#use delay(clock = 16MHz)
//****************** MÝCROCONTROLLER AYARLARI SONU ****************************
#use fast_io(B)
#use fast_io(D)
                   //UART PROTOKOLÜ BAÞLATILIYOR (FAT KÜTÜPHANESÝ ÝÇÝN GEREKLÝ)
#use RS232(UART1, BAUD = 9600, ERRORS)   
#include <benim_gps_lib.c>                      //GPS SÜRÜCÜ DOSYASI YÜKLENÝYOR
#include <lcd.c>                      //  LCD SÜRÜCÜSÜ KAYNAK DOSYASI EKLENÝYOR
#include <math.h>                  // MAT KÜTÜPHANESÝ KAYNAK DOSYAFI YÜKLENÝYOR
#include <mmcsd_m.c>               // SD CARD SÜRÜCÜSÜ KAYNAK DOSYASI EKLENÝYOR
#include <fat_m.c>                 // FAT KÜTÜPHANESÝ KAYNAK DOSYAFI YÜKLENÝYOR

//************************ DEÐÝÞKENLER TANIMLANIYOR ***************************
int8 fat_drm,say=0;
int32 sayac=0;
 FILE Logger;
 
//*****************************************************************************
void main(void) {
  char txt[4];  
              lcd_init();
   printf(lcd_putc,"\f----------HOSGELDINIZ----------");
   printf(lcd_putc,"\n----OKTAY GUNEL---SEZER KAYA----");
              delay_ms(1500);               
 
  // Initializing the FAT library as well as the SD card ---> returns 0 if OK
  printf("\r\nFAT kütüphanesi baþlatýlýyor ... \r\n");
  fat_drm = fat_init();
  
  if( fat_drm == 0) {                                  // FAT BAÞLATMA BAÞARILI
    printf("iþlem baþarýlý");
    mk_file("/GPS_Log.txt");                 // GPS_LOG.TXT DOSYASI OLUÞTURULDU
    fatopen("/GPS_Log.txt", "a", &Logger); //TXT DOSYASI ÜZERÝNE YAZILMAK ÜZERE AÇILDI   Open txt. with write permission 'w'
    fatputs("\r\n ----------------------------------------------------------------------------------- " , &Logger);
    fatputs("\r ||PIC18F4550 microcontroller ve gps modulu kullanarak GPS datalogger uygulamasi|| " , &Logger);
    fatputs("   ------------------------------------------------------------------------------------\n " , &Logger);
    fatclose(&Logger);
  } 
  else                                                   // FAT BAÞLATMA HATASI
    printf(" HATA !!!");
 
  while(TRUE) {
  
    if(kbhit()) {
    if(GPS_oku()) {

//******************SD KARTA VERÝ GÖNDERMEK VE KAYDETMEK ÝÇÝN******************
      if( enlem_ok() != 0) {          //GPS DEN KONUM GELDÝÐÝNDE KAYDI BAÞLATIR
      // printf("\n\rgps_oku... ok ");
      fatopen("/GPS_Log.txt", "a", &Logger);   
//***************** SAAT KAYDEDÝLÝYOR *****************************************
      sprintf(txt," TR SAATÝ :  %02u", GPSsaat()); 
      fatputs(txt, &Logger);
      sprintf(txt,":%02u:", GPSdakika());
      fatputs(txt, &Logger);
      sprintf(txt, "%02u", GPSsaniye());
      fatputs(txt, &Logger);
//---------------------- ENLEM BÝLGÝSÝ KAYDEDÝLÝYOR ---------------------------
      fatputs("     |   Enlem  =  ", &Logger);
      if(N_S()=='S'){
      sprintf(txt," %.6f S", enlem_ok());
      }
      else
      sprintf(txt," %.6f N", enlem_ok());
      fatputs(txt, &Logger);                                   // ENLEMÝ YAZDIR

//--------------------- BOYLAM BÝLGÝSÝ KAYDEDÝLÝYOR ---------------------------
      fatputs("       |  Boylam = ", &Logger); 
      if(E_W()=='W'){
      sprintf(txt, "%.6f W", boylam_ok());
      }
      else
      sprintf(txt, "%.6f E", boylam_ok());
      fatputs(txt, &Logger);                                  // BOYLAMI YAZDIR
    
      fatputs("\r\n" , &Logger);                           // YENÝ SATIRA BAÞLA
      fatclose(&Logger);    
                         }          
//********************LDC BÝLGÝLENDÝRME PANELÝ ÝÇÝN****************************
  if(sayac++==5) { say++; if(say==3){say=0;} sayac=0;}
   switch(say){
    case 0 :
     if(fat_drm == 0){
      printf(lcd_putc,"\fKart Takili\r\n");
      printf(lcd_putc,"\nGPSLog.txt...Kaydediliyor...\r\n");}
     else {   
      printf(lcd_putc,"\fHATA!");
      printf(lcd_putc,"\nSD Karti Takiniz"); }
        break;
    case 1 :
      printf(lcd_putc,"\f TARIH  :  %02u", GPSgun());
      printf(lcd_putc,"/%02u", GPSay());
      printf(lcd_putc,"/20%02u\r\n", GPSyil());
      printf(lcd_putc," SAAT TR:  %02u", GPSsaat()); 
      printf(lcd_putc,":%02u", GPSdakika());
      printf(lcd_putc,":%02u\r\n",GPSsaniye());
        break;
    case 2 :   
      printf(lcd_putc,"\f ENLEM   :  %.6f", enlem_ok());  
      printf(lcd_putc,"  %c\r\n", N_S());
      printf(lcd_putc," BOYLAM  :  %.6f", boylam_ok());
      printf(lcd_putc,"  %c\r\n", E_W());
      
        break;
    
               }
//*****************************************************************************
       }}}}
      

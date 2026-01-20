


  
  
////////////////////////////// KOD BAÞLANGICI /////////////////////////////////
#define _GPRMC_ 1  
#define _GPGGA_ 2 
#define _DIGER_ 3  

#include <stdint.h>
#include <stdlib.h>   
#include <string.h>   
#include <math.h>
//************************ deðiþkenler tanýmlanýyor ***************************
int1 GPRMC_OKTY = 0 , GPGGA_OKTY = 0;
uint8_t   numara = 0, yenitip = 0, term;
char yeni[6],zaman[11],tarih[7],hiz[6],rota[6],uydu[3];  
char enlem[13],boylam[13],irtifa[7],yedek[12],ns[1],ew[1];   
///////////////////////////////////////////////////////////////////////////////
void stringcpy(char *gnl1, char *gnl2, int1 gnl = 0){
   uint8_t kya = 0;  
   do {gnl2[kya + gnl] = gnl1[kya]; } while (gnl1[kya++] != '\0');        
}   
          
int1 GPS_oku() {          
   uint8_t c = getc();  
   
                switch(c) {                                                
                   case '\r': 
                     if(yenitip == _GPRMC_) GPRMC_OKTY = 1;
                     if(yenitip == _GPGGA_) GPGGA_OKTY = 1;
                     if(GPRMC_OKTY && GPGGA_OKTY ) {
                       GPRMC_OKTY = GPGGA_OKTY = 0;
                       return 1;}            
                     break; 
                     
                   case '$':               
                     term = numara = 0;
                     break;
                   case ',':   
                     yedek[numara] = '\0';
                     if(term == 0 ) {
                       stringcpy(yedek,yeni);
                       if(strcmp(yeni,"GPRMC") == 0) yenitip = _GPRMC_;
                       else if(strcmp(yeni,"GPGGA") == 0) yenitip = _GPGGA_;   
                       else  yenitip = _DIGER_;  } 
                       
//*******************************zaman icin************************************

        if(term == 1 && yenitip == _GPRMC_) {stringcpy ( yedek, zaman);}  
///////////////////////////////////////////////////////////////////////////////
//*******************************enlem icin************************************

        if((term == 3) && (yenitip == _GPRMC_)) {stringcpy ( yedek, enlem, 1);}
        if((term == 4) && (yenitip == _GPRMC_)) {
        if(yedek[0] == 'S') {
                              ns[0]='S';
                              enlem[0] ='0';}
                      else  {
                              ns[0]='N';
                              enlem[0] ='0';}
                                                 }
///////////////////////////////////////////////////////////////////////////////
//*******************************boylam icin***********************************

       if((term == 5) && (yenitip == _GPRMC_)) {stringcpy ( yedek, boylam, 1);}
       if((term == 6) && (yenitip == _GPRMC_)) {
       if(yedek[0] == 'E') {
                              ew[0]='E';
                              boylam[0] ='0';}
                        
                      else {
                              ew[0]='W';
                              boylam[0] ='0';}}
///////////////////////////////////////////////////////////////////////////////
//******************************hýz icin***************************************

               if(term == 7 && yenitip == _GPRMC_) {stringcpy ( yedek, hiz); } 
///////////////////////////////////////////////////////////////////////////////
//******************************rota icin**************************************

               if(term == 8 && yenitip == _GPRMC_) {stringcpy ( yedek, rota);} 
///////////////////////////////////////////////////////////////////////////////
//******************************tarih icin*************************************

               if(term == 9 && yenitip == _GPRMC_) {stringcpy ( yedek, tarih);}
///////////////////////////////////////////////////////////////////////////////
//*******************************uydu icin*************************************

               if(term == 7 && yenitip == _GPGGA_) {stringcpy ( yedek, uydu);} 
///////////////////////////////////////////////////////////////////////////////
//******************************irtifa icin************************************

              if(term == 9 && yenitip == _GPGGA_) {stringcpy ( yedek, irtifa);}
                   term++; numara = 0;
///////////////////////////////////////////////////////////////////////////////
                   break;
                                                         
                default:
                  yedek[numara++] = c;
                  break;
   }
   return 0;
} 
  //// uint8_t 8 bitlik pozitif tam sayý tutabilen deðiþken///
uint8_t GPSsaniye(){ return ((zaman[4] - '0' ) * 10 + (zaman[5] - '0'));} 
uint8_t GPSdakika(){ return ((zaman[2] - '0' ) * 10 + (zaman[3] - '0'));}      
uint8_t GPSsaat() {   if(((zaman[0] - '0' ) * 10 + (zaman[1] - '0'))>20) 
                      return (((zaman[0] - '0' ) * 10 + (zaman[1] - '0'))- 21);
                      if(20>=((zaman[0] - '0' ) * 10 + (zaman[1] - '0'))) 
                      return (((zaman[0] - '0' ) * 10 + (zaman[1] - '0')) + 3);
                  }

uint8_t GPSgun(){     if(((zaman[0] - '0' ) * 10 + (zaman[1] - '0'))>20) 
                      return (((tarih[0] - '0' ) * 10 + (tarih[1] - '0'))+1);
                      if(20>=((zaman[0] - '0' ) * 10 + (zaman[1] - '0'))) 
                      return ((tarih[0] - '0' ) * 10 + (tarih[1] - '0'));
                }                                                    
uint8_t GPSay() { return ((tarih[2] - '0' ) * 10 + (tarih[3] - '0'));}   
uint8_t GPSyil(){ return ((tarih[4] - '0' ) * 10 + (tarih[5] - '0'));}         
int8_t E_W() { if(ew[0]=='E') {return('E');} else return('W');}
int8_t N_S() { if(ns[0]=='N') {return('N');} else return('S');} 

float parse_rawDegree(char *term_) {
  float term_value = atof(term_)/100;
  int16_t term_dec = term_value;                
  term_value -= term_dec;
  term_value  = term_value * 5/3 + term_dec;
  return term_value ;
 } 
                                                  
float enlem_ok()  { return parse_rawDegree(enlem); }  
float boylam_ok() { return parse_rawDegree(boylam); }
float irtifa_ok() { return atof(irtifa); } 
uint8_t Uydu_ok() { return atoi(uydu);}            
float hiz_ok()    { return (atof(hiz)*1.852); }         
float rota_ok()   { return atof(rota); }                
                                                           
////////////////////////////// KOD SONU ///////////////////////////////////////
                     
                                      
      
                                                             


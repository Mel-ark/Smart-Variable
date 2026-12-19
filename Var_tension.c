
#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/adc.h"

# define POT_PIN 26  // Définition sur l"entrée analogique A0.
# define OUT_PIN 18 

int main() { // Initialisations

    stdio_init_all(); // Initialisation de l'USB.
    sleep_ms(2000);      // Laisse le temps de connection de l'USB.

    adc_init();
    adc_gpio_init(POT_PIN);
    adc_select_input(0); // Initialisation de l'adc sur le GP_IN analogique A0.
    
    gpio_init(OUT_PIN);
    gpio_set_dir(OUT_PIN, GPIO_OUT); // GPIO 18 initialisé en sortie.
    
    
    const float seuil= 3.3f /2; // Définition du seuil de comparaison 
  //qui n'est rien d'autre que la moitié de la tension d'alimentation 





 while(true)
 {
    uint16_t num = adc_read(); // Conversion numérique sur 12 bits de 0 à 4095.

    float tension = num *3.3f /4095.0f; // Tension sur le GP_OUT 18.

    gpio_put(OUT_PIN, tension <=seuil); // Comparaison avec le seuil
    // binaire de sortie 1:si tension au dessus du seuil 0: sinon.   

   printf("Tension: %.2fv\n", tension); // Affichage sur le moniteur

   sleep_ms(100); 



   
  

  }

}

#include <FastLED.h>

// --- Configuration ---

//Choix du mode d'animation
const int animChoice = 4; // 1 = Arc en ciel uni, 2 = Arc en ciel droite/gauche, 3 = Cheminée

//Definitions des variables
#define NUM_LEDS 12        // Nombre de leds total
#define LED_PIN 6          // Numero de Digital Pin à utiliser
#define COLOR_ORDER GRB    // Ordre des couleur
#define CHIPSET WS2812B    // Numero de Chipset

// L'interval de temps en millisecondes entre deux updates
#define FRAME_DELAY 20

// Definition de l'objet bandeau de Led
CRGB leds[NUM_LEDS];

// Variable définissant la luminosité (0 = noir, 255 = maximum)
int brightness = 255;

// --- Fonction d'initialisation ---
void setup() {
  // Initialisation du ruban Led grâce à la librairie FastLed
  FastLED.addLeds<CHIPSET, LED_PIN, COLOR_ORDER>(leds, NUM_LEDS)
    .setCorrection(TypicalLEDStrip);

  FastLED.setBrightness(brightness);
}

// --- Les fonctions d'animation des Leds ---

// Pattern 1: Une transition douce de couleur unies
void anim_rainbow() 
{
  FastLED.setBrightness(brightness); // Réglage de la luminosité

  // La teinte varie avec un compteur lent 
  static uint8_t gHue = 0; //On démarre la teinte (hue) à 0 (Rouge) 
  gHue++; // Et on augmente progressivement de 1 pour parcourir les couleurs de l'arc en ciel jusqu'à 255 (rouge)

  // On remplit tout le bandeau de Led d'une couleur unie
  fill_solid(leds, NUM_LEDS, CHSV(gHue, 255, 255)); // H = Hue (Teinte), S = Saturation, V = Value (valeur... 0 = éteint, 255 = 100%)

  // On envoie l'information au bandeau Led pour qu'il affiche la bonne couleur
  FastLED.show();
  delay(FRAME_DELAY); //On attend le temps nécessaire pour recommencer une nouvelle boucle
}

// Pattern 2: Une transition douce de couleur différente entre la droite et la gauche
void anim_rainbow_dual() 
{
  FastLED.setBrightness(brightness); // Réglage de la luminosité

  // La teinte varie avec un compteur lent 
  static uint8_t gHue = 0; //On démarre la teinte (hue) à 0 (Rouge) 
  gHue++; // Et on augmente progressivement de 1 pour parcourir les couleurs de l'arc en ciel jusqu'à 255 (rouge)

  // On va boucler 6 fois (NUM_LEDS /2) pour appliquer une couleur différente entre la première moitiée du ruban et la seconde
  for(int i = 0 ; i<NUM_LEDS/2;  i++)
  {
    leds[i] = CHSV(gHue, 255, 255);  // Sur la première moitié (i entre 0 et 6) on applique gHue
    leds[i+(NUM_LEDS /2)] = CHSV(gHue+125, 255, 255) ; //Sur la deuxième moitée, (i+(NUM_LEDS/2) = i+6, on applique gHue + 125, soit la moitiée de la roue chromatique.
    //On aura donc toujours des couleurs complémentaires.
  }

  // On envoie l'information au bandeau Led pour qu'il affiche la bonne couleur
  FastLED.show();
  delay(FRAME_DELAY); //On attend le temps nécessaire pour recommencer une nouvelle boucle
}

// Pattern 3: Effet feu de cheminée en couleur chaudes
void anim_fireplace()
{
  FastLED.setBrightness(brightness); // Réglage de la luminosité

  for(int i = 0; i <NUM_LEDS/2; i++) //On boucle sur la première moitiée du ruban led
  {
    float noise = inoise8(i, millis()-(i*100)); //bruit aléatoire décallé de i*100 ms par led en négatif (l'effet remonte le ruban)
    leds[i] = CHSV(noise/3-20, noise/2+125, noise);
    // HUE : "noise/3" permet de réduire le nombre de couleur impliquées à 85. "-20" permet de décaller vers le rouge plutot que le vert
    // Saturation : "noise/2" permet de limiter la variation à 125 valeurs, et +125 décalle la variation entre 125 et 255 pour des couleurs plus vives
    // Value : on a une variation entre 0 et 255 de l'intensité lumineuse
  }
  for(int i = NUM_LEDS/2; i<NUM_LEDS; i++) //On boucle sur la deuxieme moitié du ruban led
  {
    float noise = inoise8(i, millis()+(i*100)); //bruit aléatoire décallé de i*100 ms par led en positif (l'effet descend le ruban)
    leds[i] = CHSV(noise/3-20, noise/2+125, noise);
  }

  // On envoie l'information au bandeau Led pour qu'il affiche la bonne couleur
  FastLED.show();
  delay(FRAME_DELAY); //On attend le temps nécessaire pour recommencer une nouvelle boucle
}

void anim_klaus()
{
  FastLED.setBrightness(brightness); // Réglage de la luminosité

  for(int i = 0; i <NUM_LEDS; i++) //On boucle sur la première moitiée du ruban led
  {
    float noise = inoise8(i, millis()-(i*300)); //bruit aléatoire décallé de i*100 ms par led en négatif (l'effet remonte le ruban)
    if(i<3){
      leds[i] = CHSV(noise/3+100, noise/2+125, noise/2+125);
    }
    else if(i<5){
      leds[i] = CHSV(noise/8+125, noise/8+125, noise/8);
    }
    else if(i<6){
      leds[i] = CHSV(noise/10+100, noise/10-150, noise/5+200);
    }
    /*else if(i<7){
      leds[i] = CHSV(noise/10+225, noise/10+200, noise/5+200);
    }*/
    else if(i<8){
      leds[i] = CHSV(35, 255, 255);
    }
    else if(i<11){
      leds[i] = CHSV(noise/5-20, noise/5+200, noise/5+200);
    }
    else if(i<12){
      leds[i] = CHSV(noise/5+10, noise/2+125, noise/2+125);
    }
  }
    
    //leds[i] = CHSV(noise/3-20, noise/2+125, noise);
    

  // On envoie l'information au bandeau Led pour qu'il affiche la bonne couleur
  FastLED.show();
  delay(FRAME_DELAY); //On attend le temps nécessaire pour recommencer une nouvelle boucle
}

// --- Boucle Principale ---
void loop() {
  // En fonction du choix d'animation, lancer l'animation correspondante
  switch (animChoice) {
    case 1:
      anim_rainbow();
      break;

    case 2:
      anim_rainbow_dual();
      break;

    case 3:
      anim_fireplace();
      break;

    case 4:
      anim_klaus();
      break;

    default:
      // En cas d'erreur, on affiche du noir
      fill_solid(leds, NUM_LEDS, CRGB::Black);
      FastLED.show();
      break;
  }
}
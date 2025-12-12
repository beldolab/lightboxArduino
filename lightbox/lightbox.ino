#include <FastLED.h>

// --- Configuration ---

// Define the number of LEDs and the pin they are connected to
#define NUM_LEDS 12        // Total number of LEDs in your strip
#define LED_PIN 6          // Digital pin the Data line (DIN) is connected to
#define COLOR_ORDER GRB    // Or RGB, depends on your LED strip (common for NeoPixels)
#define CHIPSET WS2812B    // Or APA102, etc., based on your strip type

// Define two distinct global brightness levels
#define BRIGHTNESS_HIGH 255 // Maximum brightness (0-255)
#define BRIGHTNESS_LOW 50   // Low brightness (0-255)

// The delay between frames/updates (in milliseconds)
#define FRAME_DELAY 20

// Define the LED array object
CRGB leds[NUM_LEDS];

// Define a variable to track the current state (pattern/brightness)
int currentState = 0; // Start with state 0 (default, shows black)

// --- Setup Function ---
void setup() {
  // Initialize the FastLED library
  FastLED.addLeds<CHIPSET, LED_PIN, COLOR_ORDER>(leds, NUM_LEDS)
    .setCorrection(TypicalLEDStrip);

  // Set initial global brightness
  FastLED.setBrightness(BRIGHTNESS_HIGH);

  // Optional: Start serial for debugging
  Serial.begin(115200);
  Serial.println("FastLED Brightness Switcher Initialized.");
}

// --- Helper Functions for Patterns ---

// Pattern 1: A smooth, slow color change (High Brightness)
void pattern_color_wipe_high() {
  // Set the global brightness
  FastLED.setBrightness(BRIGHTNESS_HIGH);

  // The hue is based on a slow counter
  static uint8_t gHue = 0;
  gHue++;

  // Fill the entire strip with a solid, changing color
  fill_solid(leds, NUM_LEDS, CHSV(gHue, 255, 255)); // Full Saturation, Full Value (Brightness is controlled by setBrightness)

  // Send the data to the LEDs
  FastLED.show();
  delay(FRAME_DELAY);
}

void pattern_color_dual_high() {
  // Set the global brightness
  FastLED.setBrightness(BRIGHTNESS_HIGH);

  // The hue is based on a slow counter
  static uint8_t gHue = 0;
  gHue++;

  // Fill the entire strip with a solid, changing color
  for(int i = 0 ; i<NUM_LEDS/2;  i++)
  {
    leds[i] = CHSV(gHue, 255, 255);
    leds[i+(NUM_LEDS /2)] = CHSV(gHue+125, 255, 255) ; 
  }

  // Send the data to the LEDs
  FastLED.show();
  delay(FRAME_DELAY);
}

// Pattern 2: Alternating dots (Low Brightness)
void pattern_FirePlace_High() {
  // Set the global brightness
  FastLED.setBrightness(BRIGHTNESS_HIGH);

  // The hue is based on a slow counter
  static uint8_t gHue = 0;
  gHue++;
  float noise;
  for(int i = 0; i <NUM_LEDS; i++)
  {
    noise = inoise8(i, millis()+(i*3));
    leds[i] = CHSV(noise/5, 255, 255);
  }

  // Fill the entire strip with a solid, changing color
  

  // Send the data to the LEDs
  FastLED.show();
  delay(FRAME_DELAY);
}


// --- Main Loop ---
void loop() {
  // Check for input (Simulated Digital Input Change)
  if (digitalRead(4) == HIGH) { currentState = 1; } 
  else if (digitalRead(5) == HIGH) { currentState = 2; }
  else if (digitalRead(6) == HIGH) { currentState = 3; }
  else { currentState = 0;}
  // --- Simulating a change every 5 seconds for demonstration ---
  /*static unsigned long lastChangeTime = 0;
  if (millis() - lastChangeTime > 5000) { // Switch state every 5 seconds
    currentState = (currentState == 1) ? 2 : 1; // Toggle between 1 and 2
    Serial.print("Switching to State: ");
    Serial.println(currentState);
    lastChangeTime = millis();
  }*/
  // --- End of Simulation ---

  // State Machine to run the appropriate pattern
  switch (currentState) {
    case 1:
      pattern_color_wipe_high();
      break;

    case 2:
      pattern_FirePlace_High();
      break;

    case 3:
      pattern_color_dual_high();
      break;

    default:
      // Fallback: clear the strip if the state is invalid
      fill_solid(leds, NUM_LEDS, CRGB::Black);
      FastLED.show();
      break;
  }
}
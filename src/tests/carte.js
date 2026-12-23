// Carte simulée : ATmega328P à 16 MHz, pilote de colonnes et sélection des lignes du Colorduino.
import {
  AVREEPROM, AVRIOPort, AVRTimer, CPU, EEPROMMemoryBackend, avrInstruction,
  portBConfig, portCConfig, portDConfig, timer0Config, timer2Config,
} from 'avr8js';

const FREQUENCE = 16_000_000;
const SDA = 0x80, SCL = 0x40; // port D
const LAT = 0x02, SLB = 0x01; // port C
const BITS_PAR_LIGNE = 192;   // 8 pixels x 3 couleurs x 8 bits

export class Carte {
  /** Images successives, sans doublon : { ms, pixels }, avec pixels = 64 triplets [r, g, b]. */
  images = [];
  /** Correction du DM163 par couleur, { r, g, b } de 0 à 63. */
  correction = null;
  #registre = [];
  #bitsCorrection = [];
  #verrou = [];
  #lignes = Array(8).fill(null);
  #derniere = '';

  constructor(programme, eeprom = new EEPROMMemoryBackend(1024)) {
    const memoire = new Uint8Array(0x8000).fill(0xff);
    memoire.set(programme);
    this.eeprom = eeprom;
    this.cpu = new CPU(new Uint16Array(memoire.buffer));
    new AVRTimer(this.cpu, timer0Config);
    new AVRTimer(this.cpu, timer2Config);
    new AVREEPROM(this.cpu, eeprom);
    const [portB, portC, portD] = [portBConfig, portCConfig, portDConfig].map((p) => new AVRIOPort(this.cpu, p));
    let etatC = 0;
    portC.addListener((v) => {
      if (v & LAT && !(etatC & LAT)) this.#verrou = this.#registre.slice(-BITS_PAR_LIGNE);
      etatC = v;
    });
    portD.addListener((v, avant) => {
      const monte = (masque) => v & masque && !(avant & masque);
      // SLB bas : le registre reçoit la balance des blancs, pas une image.
      if (monte(SCL) && etatC & SLB) {
        this.#registre.push(v & SDA ? 1 : 0);
        if (this.#registre.length > 2 * BITS_PAR_LIGNE) this.#registre = this.#registre.slice(-BITS_PAR_LIGNE);
      }
      if (monte(SCL) && !(etatC & SLB)) this.#lireCorrection(v & SDA ? 1 : 0);
      if (monte(0x08)) this.#allumerLigne(6);
      if (monte(0x10)) this.#allumerLigne(7);
    });
    portB.addListener((v, avant) => {
      for (let l = 0; l < 6; l++) if (v & (1 << l) && !(avant & (1 << l))) this.#allumerLigne(l);
    });
  }

  /** 6 bits par couleur, envoyés en bleu, vert, rouge et répétés pour chaque colonne. */
  #lireCorrection(bit) {
    this.#bitsCorrection.push(bit);
    if (this.#bitsCorrection.length < 18) return;
    const [b, g, r] = [0, 6, 12].map((i) => parseInt(this.#bitsCorrection.slice(i, i + 6).join(''), 2));
    this.correction = { r, g, b };
    this.#bitsCorrection = [];
  }

  #allumerLigne(ligne) {
    if (this.#verrou.length !== BITS_PAR_LIGNE) return;
    const octets = [];
    for (let i = 0; i < BITS_PAR_LIGNE; i += 8) octets.push(parseInt(this.#verrou.slice(i, i + 8).join(''), 2));
    // Envoi de la colonne 7 à la colonne 0, en bleu, vert, rouge : à l'envers, on retrouve r, g, b.
    this.#lignes[ligne] = octets.reverse();
    if (ligne !== 7 || this.#lignes.includes(null)) return;
    const composantes = this.#lignes.flat();
    const cle = composantes.join();
    if (cle === this.#derniere) return;
    this.#derniere = cle;
    const pixels = Array.from({ length: 64 }, (_, i) => composantes.slice(i * 3, i * 3 + 3));
    this.images.push({ ms: (this.cpu.cycles / FREQUENCE) * 1000, pixels });
  }

  /** Fait tourner le programme pendant `secondes` de temps simulé. */
  avancer(secondes) {
    const fin = this.cpu.cycles + secondes * FREQUENCE;
    while (this.cpu.cycles < fin) {
      avrInstruction(this.cpu);
      this.cpu.tick();
    }
  }
}

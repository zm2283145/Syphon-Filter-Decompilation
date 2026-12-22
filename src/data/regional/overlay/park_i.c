/* Italian PAL release, PARK overlay: texts and tables that differ from the US build.
 * Transcribed from the original: texts as strings, pointers by the name of their target.
 * regional/data/objects lists the addresses and regional/data/prove_data.py compares the compiled bytes. */
extern char D_PARK_80146818[];
extern char D_PARK_80146828[];
extern const char SfPalI_PARK_801472EC[];
extern const char SfPalI_PARK_801473B8[];
extern const char SfPalI_PARK_801474D8[];
extern const char SfPalI_PARK_80147508[];
extern const char SfPalI_PARK_80147528[];
extern const char SfPalI_PARK_80147548[];
extern const char SfPalI_PARK_80147590[];
extern const long SfPalI_PARK_801475BC;
extern const char SfPalI_PARK_801475C0[];
extern const char SfPalI_PARK_801475F4[];
extern const char SfPalI_PARK_80147620[];
extern const char SfPalI_PARK_80147640[];
extern const char SfPalI_PARK_80147674[];
extern const char SfPalI_PARK_8014769C[];
extern const char SfPalI_PARK_801476D0[];
extern const char SfPalI_PARK_801476E4[];
extern long SfPalI_PARK_801498E4[];

const long SfPalI_PARK_801472DC[4] = {
    1, 1, 1, 0,
};
const char SfPalI_PARK_801472EC[] = "I terroristi oppongono una forte resistenza. Secondo i servizi segreti dell'agenzia Anton Girdeux \350 a capo dell'operazione parco. Agisci con cautela. Abbiamo perduto i contatti con la squadra di Jenkins.";
const char SfPalI_PARK_801473B8[] = "MESSAGGI DI BENTON:\n\nMissione cambiata: il CBDC ha richiesto intervento e assistenza diretti. I nuovi ordini sono: individuare le bombe virali, collocare segnali autoguidanti, aspettare l'arrivo del CBDC e fornire fuoco di copertura. L'esplosione delle bombe \350 prevista entro un'ora.\n";
const char SfPalI_PARK_801474D8[] = "24/08 00:45\n";
const char SfPalI_PARK_80147508[] = "Raggiungi il Freedom Memorial";
const char SfPalI_PARK_80147528[] = "Elimina l'artificiere Marcos";
const char SfPalI_PARK_80147548[] = "Impadronisciti delle apparecchiature di comunicazione dei terroristi";
const char SfPalI_PARK_80147590[] = "Soccorri gli agenti del CBDC in ostaggio";
const long SfPalI_PARK_801475BC = 0;
const char SfPalI_PARK_801475C0[] = "Non danneggiare le apparecchiature di comunicazione";
const char SfPalI_PARK_801475F4[] = "Disinnesca tutte le bombe entro 20 minuti";
const char SfPalI_PARK_80147620[] = "Non danneggiare alcuna bomba";
const char SfPalI_PARK_80147640[] = "Non uccidere alcun membro della squadra d'attacco";
const char SfPalI_PARK_80147674[] = "Individua e disinnesca %d bombe virali";
const char SfPalI_PARK_8014769C[] = "Individua e disinnesca le restanti %d bombe virali";
const char SfPalI_PARK_801476D0[] = "Bombe restanti: %d";
const char SfPalI_PARK_801476E4[] = "Apparecchiature di comunicazione danneggiate";
long SfPalI_PARK_801498E4[7] = {
    (long)SfPalI_PARK_801473B8, (long)SfPalI_PARK_801472EC, (long)D_PARK_80146828, (long)D_PARK_80146818, (long)SfPalI_PARK_801474D8, 2,
    (long)SfPalI_PARK_801498E4,
};
long SfPalI_PARK_80149900[5] = {
    (long)&SfPalI_PARK_801475BC, (long)SfPalI_PARK_80147590, (long)SfPalI_PARK_80147548, (long)SfPalI_PARK_80147528, (long)SfPalI_PARK_80147508,
};
long SfPalI_PARK_80149914[4] = {
    (long)SfPalI_PARK_80147640, (long)SfPalI_PARK_80147620, (long)SfPalI_PARK_801475F4, (long)SfPalI_PARK_801475C0,
};
long ParkCountTexts[3] = {
    (long)SfPalI_PARK_80147674, (long)SfPalI_PARK_8014769C, (long)SfPalI_PARK_8014769C,
};
long ParkDefuseFormats[2] = {
    (long)SfPalI_PARK_801476D0, (long)SfPalI_PARK_801476D0,
};
long sf_park_msg_80148BD8 = (long)SfPalI_PARK_801476E4;

/* French PAL release, PARK overlay: texts and tables that differ from the US build.
 * Transcribed from the original: texts as strings, pointers by the name of their target.
 * regional/data/objects lists the addresses and regional/data/prove_data.py compares the compiled bytes. */
extern char D_PARK_80146828[];
extern const char SfPalF_PARK_80146D24[];
extern const char SfPalF_PARK_80146DDC[];
extern const char SfPalF_PARK_80146EF8[];
extern const char SfPalF_PARK_80146F08[];
extern const char SfPalF_PARK_80146F2C[];
extern const char SfPalF_PARK_80146F50[];
extern const char SfPalF_PARK_80146F60[];
extern const char SfPalF_PARK_80146F90[];
extern const long SfPalF_PARK_80146FAC;
extern const char SfPalF_PARK_80146FB0[];
extern const char SfPalF_PARK_80146FD0[];
extern const char SfPalF_PARK_80147004[];
extern const char SfPalF_PARK_80147020[];
extern const char SfPalF_PARK_80147054[];
extern const char SfPalF_PARK_80147074[];
extern const char SfPalF_PARK_801470A0[];
extern const char SfPalF_PARK_801470C8[];
extern const char SfPalF_PARK_801470DC[];
extern const char SfPalF_PARK_801470F0[];
extern long SfPalF_PARK_801492E4[];

const long SfPalF_PARK_80146D14[4] = {
    1, 1, 1, 0,
};
const char SfPalF_PARK_80146D24[] = "La r\351sistance terroriste est forte. Le contact de l'agence informe qu'Anton Girdeux dirige l'op\351ration du Parc. Fais attention. Nous avons perdu tout contact avec l'\351quipe de Jenkin.";
const char SfPalF_PARK_80146DDC[] = "MESSAGE DE BENTON :\n\nChangement de mission : le CBDC a demand\351 une intervention et une assistance directe. Ta nouvelle mission consiste \340 localiser les bombes, planter les balises, attendre l'arriv\351e du CBDC et le couvrir. Les bombes sont programm\351es pour exploser dans une heure.\n";
const char SfPalF_PARK_80146EF8[] = "08/24 00h45\n";
const char SfPalF_PARK_80146F08[] = "Parc de Washington ";
const char SfPalF_PARK_80146F2C[] = "Va jusqu'au M\351morial de la Libert\351";
const char SfPalF_PARK_80146F50[] = "Elimine Marcos";
const char SfPalF_PARK_80146F60[] = "Mets le transmetteur des terroriste en s\351curit\351";
const char SfPalF_PARK_80146F90[] = "Lib\350re les otages du CBDC";
const long SfPalF_PARK_80146FAC = 0;
const char SfPalF_PARK_80146FB0[] = "N'endommage pas le transmetteur";
const char SfPalF_PARK_80146FD0[] = "D\351samorce toutes les bombes en moins de 20 minutes ";
const char SfPalF_PARK_80147004[] = "N'endommage pas les bombes";
const char SfPalF_PARK_80147020[] = "Ne tue aucun membre de l'\351quipe des manifestants";
const char SfPalF_PARK_80147054[] = "Localise et d\351samorce %d bombes";
const char SfPalF_PARK_80147074[] = "Localise et d\351samorce %d bombes restantes";
const char SfPalF_PARK_801470A0[] = "Localise et d\351samorce la derni\350re bombe";
const char SfPalF_PARK_801470C8[] = "%d bombes restantes";
const char SfPalF_PARK_801470DC[] = "%d bombe restante";
const char SfPalF_PARK_801470F0[] = "Centre de communications endommag\351";
long SfPalF_PARK_801492E4[7] = {
    (long)SfPalF_PARK_80146DDC, (long)SfPalF_PARK_80146D24, (long)D_PARK_80146828, (long)SfPalF_PARK_80146F08, (long)SfPalF_PARK_80146EF8, 2,
    (long)SfPalF_PARK_801492E4,
};
long SfPalF_PARK_80149300[5] = {
    (long)&SfPalF_PARK_80146FAC, (long)SfPalF_PARK_80146F90, (long)SfPalF_PARK_80146F60, (long)SfPalF_PARK_80146F50, (long)SfPalF_PARK_80146F2C,
};
long SfPalF_PARK_80149314[4] = {
    (long)SfPalF_PARK_80147020, (long)SfPalF_PARK_80147004, (long)SfPalF_PARK_80146FD0, (long)SfPalF_PARK_80146FB0,
};
long ParkCountTexts[3] = {
    (long)SfPalF_PARK_80147054, (long)SfPalF_PARK_80147074, (long)SfPalF_PARK_801470A0,
};
long ParkDefuseFormats[2] = {
    (long)SfPalF_PARK_801470C8, (long)SfPalF_PARK_801470DC,
};
long sf_park_msg_80148BD8 = (long)SfPalF_PARK_801470F0;

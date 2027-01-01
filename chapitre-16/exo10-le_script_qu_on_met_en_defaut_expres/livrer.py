#!/usr/bin/env python3
"""Script de livraison. Par defaut il verifie et montre ; il n'agit qu'avec --livrer."""
import argparse
import os
import re
import shutil
import subprocess
import sys

COULEURS = re.compile(r"\x1b\[[0-9;]*[A-Za-z]")


def arret(message):
    print("ARRET " + message)
    print("RIEN N'A ETE FAIT")
    sys.exit(1)


def trouver_adb():
    adb = shutil.which("adb")
    if adb:
        return adb
    sdk = os.path.join(os.environ.get("LOCALAPPDATA", ""), "Android", "Sdk",
                       "platform-tools", "adb.exe")
    return sdk if os.path.isfile(sdk) else None


def lire_liste(args, adb):
    if args.appareils_fichier:
        print("SIMULATION : liste des appareils lue dans un fichier, pas par adb")
        with open(args.appareils_fichier, encoding="utf-8-sig") as f:
            return f.read()
    if adb is None:
        arret("ADB INTROUVABLE : impossible de verifier les appareils")
    resultat = subprocess.run([adb, "devices"], capture_output=True, text=True)
    if resultat.returncode != 0:
        arret("ADB EN ECHEC : impossible de verifier les appareils")
    return resultat.stdout


def appareils_prets(sortie):
    sortie = COULEURS.sub("", sortie)
    return [l.split()[0] for l in sortie.splitlines() if l.split()[1:] == ["device"]]


def dans_le_depot(chemin):
    resultat = subprocess.run(["git", "rev-parse", "--show-toplevel"], capture_output=True,
                              text=True, cwd=os.path.dirname(os.path.abspath(__file__)))
    if resultat.returncode != 0:
        arret("DEPOT INTROUVABLE : impossible de verifier la place de la cle")
    depot = os.path.normcase(os.path.realpath(resultat.stdout.strip()))
    cible = os.path.normcase(os.path.realpath(chemin))
    return cible.startswith(depot + os.sep)


def main():
    p = argparse.ArgumentParser(description="Livraison d'un paquet Android")
    p.add_argument("--config", default="Debug", choices=["Debug", "Release"])
    p.add_argument("--cle", help="fichier de la cle de signature, hors du depot")
    p.add_argument("--apk", help="paquet deja signe a installer")
    p.add_argument("--journal", default="journal-portage.txt")
    p.add_argument("--appareils-fichier", help="essai sans telephone : sortie de adb devices")
    p.add_argument("--livrer", action="store_true", help="agir pour de bon")
    args = p.parse_args()

    # 1. Une configuration de mise au point rend malade.
    if args.config != "Release":
        arret("CONFIGURATION : " + args.config + " au lieu de Release")
    print("OK configuration Release")

    # 2. Un paquet non signe ne s'installe pas.
    if not args.cle or not os.path.isfile(args.cle):
        arret("SANS CLE : aucune cle de signature trouvee")
    print("OK cle de signature presente")

    # 3. Une cle commitee est compromise pour toujours.
    if dans_le_depot(args.cle):
        arret("CLE DANS LE DEPOT : deplacez-la hors du depot")
    print("OK cle hors du depot")

    # 4 et 5. Exactement un appareil.
    adb = trouver_adb()
    prets = appareils_prets(lire_liste(args, adb))
    if len(prets) == 0:
        arret("AUCUN APPAREIL : branchez-en un et acceptez la connexion")
    if len(prets) > 1:
        arret("PLUSIEURS APPAREILS : " + str(len(prets)) + " branches")
    print("OK un appareil : " + prets[0])

    # Remarque qui ne bloque pas.
    if not os.path.isfile(args.journal):
        print("RAPPEL journal de portage absent (ne bloque pas)")

    if not args.livrer:
        print("Ce que je ferais : installer le paquet sur " + prets[0])
        print("RIEN N'A ETE FAIT : relancez avec --livrer pour agir")
        return

    if args.appareils_fichier:
        arret("SIMULATION : on ne livre pas vers un appareil simule")
    if not args.apk or not os.path.isfile(args.apk):
        arret("PAQUET MANQUANT : donnez --apk")
    resultat = subprocess.run([adb, "-s", prets[0], "install", "-r", args.apk])
    if resultat.returncode != 0:
        arret("INSTALLATION EN ECHEC")
    print("LIVRE sur " + prets[0])


if __name__ == "__main__":
    main()


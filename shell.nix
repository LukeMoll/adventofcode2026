{ pkgs ? import <nixpkgs> {} }:

pkgs.mkShell {
#  name = "impurePythonEnv";

  buildInputs = with pkgs; [
    gcc
    bear
  ];

}


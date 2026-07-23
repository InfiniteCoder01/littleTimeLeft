{
  inputs = {};
  outputs = { nixpkgs, ... }: let
    system = "x86_64-linux";
    pkgs = import nixpkgs { inherit system; };
  in {
    devShells.${system}.default = pkgs.mkShell {
      packages = with pkgs; [
        libGL
        libx11
        libx11.dev
        libxcursor
        libxi
        libxinerama
        libxrandr
      ];
      LD_LIBRARY_PATH = pkgs.lib.makeLibraryPath [ pkgs.alsa-lib ];
    };
  };
}

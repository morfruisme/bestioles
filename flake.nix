{
  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
  };

  outputs = { self, nixpkgs }:
    let
      system = "x86_64-linux";
      pkgs = nixpkgs.legacyPackages.${system}; in {

    devShells.${system}.default = pkgs.mkShell {
      nativeBuildInputs = with pkgs; [
        gnumake bear pkg-config
        gcc gdb clang-tools
      ];
      buildInputs = with pkgs; [
        raylib libGL
        # xorg.libX11 xorg.libXcursor xorg.libXi xorg.libXrandr xorg.libXinerama
        wayland wayland-protocols libxkbcommon
      ];
      LD_LIBRARY_PATH = with pkgs; lib.makeLibraryPath [
        libGL wayland libxkbcommon # pkgs.xorg.libX11
      ];
    };
  };
}

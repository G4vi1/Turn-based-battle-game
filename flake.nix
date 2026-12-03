{
  description = "Development environment for the Turn Based Battle Game";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixos-26.05";
  };

  outputs = { nixpkgs, ... }:
    let
      supportedSystems = [
        "x86_64-linux"
        "aarch64-linux"
      ];

      forEachSystem = nixpkgs.lib.genAttrs supportedSystems;
    in
    {
      devShells = forEachSystem (
        system:
        let
          pkgs = import nixpkgs {
            inherit system;
          };
        in
        {
          default = pkgs.mkShell {
            packages = with pkgs; [
              cmake
              ninja
              gcc
              emscripten
              python3
              pkg-config
            ];

            shellHook = ''
              echo "Turn Based Battle Game development environment"
              echo "Desktop: CMake + GCC + Ninja"
              echo "Web: Emscripten + WebAssembly"
            '';
          };
        }
      );
    };
}


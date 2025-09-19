{
  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixpkgs-unstable";

    git-hooks = {
      url = "github:cachix/git-hooks.nix";
      inputs.nixpkgs.follows = "nixpkgs";
    };
  };

  outputs = { self, nixpkgs, git-hooks }: let
    system = "x86_64-linux";
    pkgs = nixpkgs.legacyPackages.${system};
  in {
    formatter.${system} = pkgs.alejandra;

    devShells.${system} = {
      default = pkgs.mkShell {
        env = {
          IMGUI_DIR = pkgs.imgui.src;
          MAKEFLAGS = "-j";
          LD_LIBRARY_PATH = pkgs.lib.makeLibraryPath (with pkgs; [
            mesa
          ]);
        };
        packages = with pkgs; [
          clang
          gnumake
          gtkmm
          pkg-config
          alejandra
          mpv
          libGL
          libGLU
          glew
          glm
        ];
      };
    };
  };
}

{
  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixpkgs-unstable";
    pre-commit-hooks.url = "github:cachix/pre-commit-hooks.nix";
    clang-format.url = "path:./clang-format";
  };

  outputs = {
    self,
    nixpkgs,
    pre-commit-hooks,
    clang-format,
  }: let
    system = "x86_64-linux";
    pkgs = nixpkgs.legacyPackages.${system};
  in {
    checks.${system}.pre-commit-check = pre-commit-hooks.lib.${system}.run {
      src = ./.;
      hooks = {
        alejandra.enable = true;
        cmake-format.enable = true;
        clang-format = {
          enable = true;
          entry = "${clang-format.packages.${system}.default}/bin/clang-format -i";
          files = "\\.(c|cpp|h|hpp)$";
        };
      };
    };

    devShells.${system} = {
      default =
        pkgs.mkShell.override {
          stdenv = pkgs.gcc15Stdenv;
        } {
          inputsFrom = [self.packages.${system}.lidea];
          buildInputs = [pkgs.stdenv.cc.cc.lib];
          packages = [clang-format.packages.${system}.default];
          inherit (self.checks.${system}.pre-commit-check) shellHook;
        };
    };

    packages.${system} = {
      lidea =
        (pkgs.callPackage (
          {
            stdenv,
            cmake,
            pkg-config,
            sqlite,
            sqlite_orm,
            libcpr,
            gtkmm4,
            nlohmann_json,
            # gstreamer
            gst_all_1,
          }:
            stdenv.mkDerivation {
              name = "lidea";
              src = ./.;
              nativeBuildInputs = [
                cmake
                pkg-config
                pkgs.python3
              ];
              buildInputs = [
                sqlite
                sqlite_orm
                libcpr
                gtkmm4
                nlohmann_json
                gst_all_1.gstreamer
                gst_all_1.gst-plugins-base
                gst_all_1.gst-plugins-good # codecs
                gst_all_1.gst-plugins-rs # for gtk4paintablesink
                gst_all_1.gst-libav # ffmpeg support
                gst_all_1.gst-vaapi # hardware acceleration
                gst_all_1.gst-plugins-bad
                gst_all_1.gst-plugins-ugly
              ];
            }
        ) {})
      .override {
          stdenv = pkgs.gcc15Stdenv;
        };
    };

    formatter.${system} = pkgs.alejandra;
  };
}

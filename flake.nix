{
  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixpkgs-unstable";
  };

  outputs = {
    self,
    nixpkgs,
  }: let
    system = "x86_64-linux";
    pkgs = nixpkgs.legacyPackages.${system};
  in {
    devShells.${system} = {
      default =
        pkgs.mkShell.override {
          stdenv = pkgs.gcc15Stdenv;
        } {
          inputsFrom = [self.packages.${system}.lidea];
          buildInputs = [pkgs.stdenv.cc.cc.lib];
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

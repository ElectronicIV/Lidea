{
  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixpkgs-unstable";
  };

  outputs = { self, nixpkgs }: let
    system = "x86_64-linux";
    pkgs = nixpkgs.legacyPackages.${system};
  in {
    devShells.${system} = {
      default = pkgs.mkShell {
        packages = with pkgs; [
          gnumake
          cmake
          pkg-config
          sqlite
          curl
          openssl
          libsysprof-capture
          pcre2
          libunwind
          elfutils
          orc
          gtkmm4
          gst_all_1.gstreamer
          gst_all_1.gst-plugins-base
          gst_all_1.gst-plugins-good
          gst_all_1.gst-plugins-rs
          gst_all_1.gst-libav
          gst_all_1.gst-vaapi
          glib-networking
          cpr
          nlohmann_json
          sqlite_orm
          libgcc
        ];
        shellHook = ''
          export GIO_MODULE_DIR=${pkgs.glib-networking}/lib/gio/modules
          export PKG_CONFIG_PATH="${pkgs.libsysprof-capture}/lib/pkgconfig:${pkgs.pcre2.dev}/lib/pkgconfig:${pkgs.libunwind}/lib/pkgconfig:${pkgs.elfutils}/lib/pkgconfig:${pkgs.orc}/lib/pkgconfig:$PKG_CONFIG_PATH"
        '';
      };
    };
  };
}

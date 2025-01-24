/* ----------------------------------------------------------------------------
* gxinterface -- Gtk+ Extended Interface
* GxInterface source
* ----------------------------------------------------------------------------
* copyright © 2006, 2007, 2008, 2009, 2010 Jérôme BENHAÏM <benhaimjerome@gmail.com>
*
* ----------------------------------------------------------------------------
*
*   This file is part of GxInterface.
*
*	 GxInterface is free software: you can redistribute it and/or modify
*   it under the terms of the GNU General Public License as published by
*   the Free Software Foundation, either version 3 of the License, or
*   any later version.
*
*   This program is distributed in the hope that it will be useful,
*   but WITHOUT ANY WARRANTY; without even the implied warranty of
*   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
*   GNU General Public License for more details.
*
*   You should have received a copy of the GNU General Public License
*  along with this program.  If not, see <http://www.gnu.org/licenses/>.
*
* ----------------------------------------------------------------------------
*/
#include "gxinterface.h"
/* class Ge_interface */
Gx_interface::Gx_interface(int argc, char *argv[]) { LOG_IN();
    try{
        /* I/O init */
        Gio::init(); // init giomm and gtkmm
        /* init of error code */
        error = NULL;
        /* Gtk init */
        Gtk::Main kit(argc, argv);
        /* analyse of command line parameters */
        analyseparam(argc, argv);
        //setup_log_handlers ();

        /* interface init */
        if( itype == Glib::ustring("interface")) {
            module_manager=new Gemod(iname);
            if(module_manager){
                kit.run( *(module_manager->get_main()));
            };
        };
        if(itype == Glib::ustring("module")) {
            module_manager=new Gemod(iname,0);
            if(module_manager){
                if(module_manager->get_window()){
                    kit.run(*(module_manager->get_window()));
                };
            };
        };
    }catch(const Glib::Exception& ex){
        LOG_OUT();
        throw;
    };
    LOG_OUT();
};

Gx_interface::~Gx_interface(){ LOG_IN(); delete module_manager; LOG_OUT(); };

uint Gx_interface::analyseparam(int argc, char *argv[]) { LOG_IN();
    int i;
    /* TODO: use C++ getopts */
    /* analyse argument of command line */
    itype="interface";
    iname=UI_FILE;
    for ( i = 1; i <= argc; i++) {
        if ( (argv[i] != NULL) && (Glib::ustring(argv[i]) == "-i")
        && (argv[i+1] != NULL) && (Glib::ustring(argv[i+1]) != "") ){  // -f and name as argument
            FILE *file = fopen(argv[i+1],"r");
            if ( file == NULL ) {						// try open fil
                iname=UI_FILE;
                std::cout << _("!!! Le fichier d'interface ")<<argv[i+1]<<_(" n'existe pas !!!") << std::endl;
                std::cout << _("Chargement du fichier d'interface par defaut. ") << std::endl;
            }else{
            iname=Glib::ustring(argv[i+1]);
            fclose(file);
            };
        };
        if ( (argv[i] != NULL) && (Glib::ustring(argv[i]) == "-m")
        && (argv[i+1] != NULL) && (Glib::ustring(argv[i+1]) != "") ){  // -m and name as argument
            FILE *file = fopen(argv[i+1],"r");
            if ( file == NULL) {						// try open fil
                iname=UI_FILE;
                std::cout << _("!!! Le module ") << argv[i+1] << _(" n'existe pas !!!") << std::endl;
                std::cout << _("Chargement du fichier d'interface par defaut. ") << std::endl;
            }else{
            itype="module";
            iname=Glib::ustring(argv[i+1]);
            std::cout << _("Chargement d'un module.") <<std::endl;
            fclose(file);
            };
        };
    };
    std::cout << _("Chargement du fichier: ")<< iname <<" ."<<std::endl;
    LOG_OUT();
return 0;
};

//Glib::ustring Gx_interface::get_itype(){ LOG_IN(); return itype; LOG_OUT(); };




bool test(){

	const int Pt_Bin = 2;
	const int Range_Bin = 5;

	double MassWindow_XLow[3][Pt_Bin][Pt_Bin][Range_Bin] ={0};
	double MassWindow_XHigh[3][Pt_Bin][Pt_Bin][Range_Bin]={0};;

	double MassWindow_YLow[3][Pt_Bin][Pt_Bin][Range_Bin]={0};;
	double MassWindow_YHigh[3][Pt_Bin][Pt_Bin][Range_Bin]={0};;

	std::string InFile="LLbar.txt";
	std::ifstream in(InFile);
    if (!in) return false;

    using Table = double (*)[Pt_Bin][Pt_Bin][Range_Bin];
    const std::map<std::string, Table> windows = {
        {"MassWindow_XLow",  MassWindow_XLow},
        {"MassWindow_XHigh", MassWindow_XHigh},
        {"MassWindow_YLow",  MassWindow_YLow},
        {"MassWindow_YHigh", MassWindow_YHigh}
    };

    int type = -1, pt1 = -1, pt2 = -1;
    bool readAny = false;
    std::string line;
    while (std::getline(in, line)) {
        if (std::sscanf(line.c_str()," # PairType_Bin=%d Li_PtBin=%d Lj_PtBin=%d",&type, &pt1, &pt2) == 3) {
            if (type < 0 || type >= 3 ||pt1 < 0 || pt1 >= Pt_Bin || pt2 < 0 || pt2 >= Pt_Bin) return false;
            continue;
        }

        std::istringstream row(line);
        std::string name, token;
        if (!(row >> name)) continue;

        auto it = windows.find(name);
        if (it == windows.end()) continue;
        if (type < 0) return false;

        auto& values = it->second[type][pt1][pt2];
        for (double& value : values) {
            if (!(row >> token)) return false;
            value = std::stod(token);  
        }
        readAny = true;
    }


    for(int i1=0;i1 < 3; i1++){
    	for(int i2=0;i2<Pt_Bin;i2++){
    		for(int i3 =0;i3 <Pt_Bin;i3++){
    			for(int i4 =0 ;i4 < Range_Bin;i4++){
    				std::cout<<MassWindow_XLow[i1][i2][i3][i4];
    			}
    			std::cout<<std::endl;
    			std::cout<<std::endl;
    		}
    	}
    }


    return readAny && !in.bad();
}
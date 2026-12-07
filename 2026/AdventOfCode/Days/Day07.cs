using System.Text.RegularExpressions;
using AdventOfCode.Loader;

namespace AdventOfCode.Days;

public static partial class Day07
{
    [AdventOfCodeTask(day: 7, challengeType: ChallengeType.First)]
    public static void Run1()
    {
        var methods = GetMethods();
        var shovel = GetValue(methods, "SHOVEL");
        Console.WriteLine($"Part 1: {shovel.X},{shovel.Y}");
    }
    
    [AdventOfCodeTask(day: 7, challengeType: ChallengeType.Second)]
    public static void Run2()
    {
        var methods = GetMethods(withInverses: true);
        var shovel = GetValue(methods, "X");
        Console.WriteLine($"Part 1: {shovel.X},{shovel.Y}");
    }

    private static Point GetValue(ILookup<string, Func<Func<string, Point?>, Point?>> methods,
        string pointName)
    {
        var pointsToCalc = new Queue<string>();
        var tried = new HashSet<string>();
        var valuesByName = new Dictionary<string, Point>();

        while (!valuesByName.ContainsKey(pointName))
        {
            tried.Clear();
            Enqueue(pointName);
            while (pointsToCalc.Any())
            {
                var pName = pointsToCalc.Dequeue();
                if (valuesByName.ContainsKey(pName))
                {
                    continue;
                }

                foreach (var method in methods[pName])
                {
                    var point = method(ValueOrCalc);
                    if (point is null)
                    {
                        continue;
                    }

                    valuesByName.Add(pName, point);
                    break;
                }
            }
        }

        return valuesByName[pointName];

        Point? ValueOrCalc(string name)
        {
            if (valuesByName.TryGetValue(name, out var value))
            {
                return value;
            }
            
            Enqueue(name);
            return null;
        }

        void Enqueue(string name)
        {
            if (!tried.Add(name)) return;
            pointsToCalc.Enqueue(name);
        }
    }

    private static ILookup<string, Func<Func<string, Point?>, Point?>> GetMethods(bool withInverses = false)
    {
        return Input.Split("\n")
            .SelectMany<string, (string, Func<Func<string, Point?>, Point?>)>(line =>
            {
                (string, Func<Func<string, Point?>, Point?>) fDef;
                if (AtRegex.Match(line) is { Success: true } match)
                {
                    return [(match.Groups[1].Value, _ => At(match.Groups[2].Value, match.Groups[3].Value))];
                }

                if (OffsetRegex.Match(line) is { Success: true } match2)
                {
                    var pointA = match2.Groups[1].Value;
                    var pointB = match2.Groups[4].Value;
                    var x = int.Parse(match2.Groups[2].Value);
                    var y =  int.Parse(match2.Groups[3].Value);
                    fDef = (pointA, f => Offset(f, x, y, pointB));
                    return withInverses
                        ? [fDef, (pointB, f => Offset(f, -x,-y, pointA))]
                        : [fDef];
                }

                if (BetweenRegex.Match(line) is { Success: true } match3)
                {
                    var pointA = match3.Groups[1].Value;
                    var pointB = match3.Groups[2].Value;
                    var pointC = match3.Groups[3].Value;
                    fDef = (pointA, f => Between(f, pointB, pointC));
                    return withInverses
                        ? [fDef,
                            (pointB, f => BetweenInverse(f, pointA, pointC)),
                            (pointC, f => BetweenInverse(f, pointA, pointB))]
                        : [fDef];
                }

                return [];
            })
            .ToLookup(g => g.Item1, g => g.Item2);
    }

    [GeneratedRegex(@"(.+) is at ([\-\+]?[0-9]+),([\-\+]?[0-9]+)")]
    private static partial Regex AtRegex { get; }

    private static Point At(string x, string y)
    {
        return new(int.Parse(x), int.Parse(y));
    }

    [GeneratedRegex(@"(.+) is ([\-\+]?[0-9]+),([\-\+]?[0-9]+) from (.+)")]
    private static partial Regex OffsetRegex { get; } //inverse is also true....

    private static Point? Offset(Func<string, Point?> getValue, int offX, int offY, string nameB)
    {
        var point = getValue(nameB);
        if (point is null) return null;
        return new Point(point.X + offX, point.Y + offY);
    }

    [GeneratedRegex(@"(.+) is between (.+) and (.+)")]
    private static partial Regex BetweenRegex { get; }

    private static Point? Between(Func<string, Point?> getValue, string nameB, string nameC)
    {
        var pointB = getValue(nameB);
        var pointC = getValue(nameC);
        if (pointB is null || pointC is null) return null;
        return new Point((pointB.X + pointC.X) / 2, (pointB.Y + pointC.Y) / 2);
    }

    private static Point? BetweenInverse(Func<string, Point?> getValue, string nameMiddle, string nameC)
    {
        var pointMiddle = getValue(nameMiddle);
        var pointC = getValue(nameC);
        if (pointMiddle is null || pointC is null) return null;
        // 2 <> 4 <> 6
        // => 4 - 6 = -2 => 4 + -2
        // => 4 - 2 = 2 => 4 + 2
        var diffX = pointMiddle.X - pointC.X;
        var diffY = pointMiddle.Y - pointC.Y;
        return new Point(pointMiddle.X + diffX, pointMiddle.Y + diffY);
    }

    private record Point(int X, int Y);

    // private const string Input = "A is at 10606,13707\nB is +17,-161 from A\nC is -91,+60 from D\nE is at 10379,13888\nG is +0,-0 from H\nSHOVEL is between F and C\nF is at 9960,13817\nD is between E and B";
    private const string Input = "JNDH is +160,-250 from NR\nSVMDV is at 15436,11803\nKMD is between KCSFNS and BCS\nTSGHV is between FHKBKV and SVKDK\nMJP is between SSF and VDMWCK\nPKM is -139,+138 from CT\nWWQNPT is between VWMSK and BHRSTT\nHGCVK is between WRVHCK and JTGVN\nGM is at 14717,12142\nFSNJ is +146,+32 from VJKCT\nHRPHHP is -79,+85 from JCKDP\nRCR is between NK and DPMNGJ\nFVGCD is between HNGJJ and SFR\nMNKWSS is +269,-185 from TM\nTWBJR is between NDN and JNDH\nWGP is -108,-19 from CHPGN\nVBRN is between G and PJWP\nNDN is between TNVRWG and RGN\nGBVCGC is between MSCTD and PPQB\nDVSNJ is between BSC and RBBWG\nNRM is at 14513,12127\nMMSNGV is -164,+12 from DMVT\nPHH is between BPGRK and VD\nMPTPRJ is at 15274,12439\nBCW is at 15209,11596\nCJ is between MJM and TSDHJ\nWJCMPS is between TWVM and GFRSFF\nVWMSK is +124,+254 from VJBTMD\nSJV is -135,-97 from JVWCCW\nSGM is -32,+43 from WCQ\nCVB is +109,-86 from FD\nVKJJ is at 15114,12771\nR is +131,-94 from GVJ\nDQTVF is -21,+104 from T\nPKM is -139,+138 from GTBPN\nBF is between CRHWR and PVNT\nCTF is +207,+116 from NV\nRSPRQ is between FJSK and QVKJPC\nHDVPD is between PRFBC and TVQRFF\nDMTRR is -296,+204 from HPTH\nCCPGJ is -263,+238 from GG\nDDKTFJ is -90,-192 from FTMPJ\nVPWD is -200,-147 from SNBR\nWWRBRN is between QFTM and WKTHK\nF is between BP and WCK\nRC is between PR and CNN\nSNBR is +14,-175 from TK\nHPP is between BJR and FVD\nCDKR is -294,-82 from NQKH\nJR is between RH and THMW\nVHHNRG is +62,+116 from NKD\nMHPJ is between BFDJS and KFWTHT\nN is at 16282,12240\nSTNFJ is -37,+164 from BDMN\nKJHVM is between Q and BBRWS\nRFDQKG is at 15282,11398\nFC is at 14321,12342\nSFTPK is between HPDW and HTS\nJJCN is between TPR and RKQDB\nSPTQP is between QNNMJ and TSPNF\nPBCRN is between WRVHCK and PPMDC\nVJGJSF is +208,-85 from MWWQWH\nGMQJGD is at 15063,11925\nMJDF is between TCRCWQ and MBG\nMNH is +138,+184 from QHJT\nFVD is +96,+169 from RWMSKT\nQKSWNM is between MTHQT and QCT\nSSGJS is +149,-87 from FJSK\nJKNND is between K and P\nHSKM is at 14125,12923\nGVQDSN is between KF and PCP\nD is -31,-354 from RWNSV\nGTCGH is -71,+23 from CCPGJ\nMWM is between FBVQ and JFVQF\nMKM is between RPB and NCVJ\nWWPJ is -12,-54 from BJD\nRWNSV is between TDS and QJ\nMQJF is +333,+188 from BBV\nPJWP is at 15923,11013\nSRBMT is -109,-148 from MWSB\nRC is between KJR and CNN\nQDJ is between WGGTV and RDDG\nCDJWFF is -123,+5 from BRMC\nBJBTDS is -145,+61 from MDMV\nSSNJW is between KWQS and ND\nWPQDVF is +308,-171 from MGKSHV\nRSW is between BK and NRJSJK\nWDSWH is +116,+133 from RJWWHC\nNNF is -262,+135 from VMS\nDWBGTB is -175,-195 from TV\nQPR is at 15201,12369\nVJ is +28,-61 from QVPFMJ\nHQ is between VMS and GN\nQSQS is -168,+7 from FTCTG\nKFWKRS is between QM and MK\nSDBHRK is between CCDC and VVF\nVKJJ is between KT and KHGPT\nSMBSC is between MWHGQ and MV\nWW is at 15127,13121\nHVHRKD is between KNV and SJH\nWW is -120,+206 from VHRT\nHPR is between PVNT and CRHWR\nMWJ is -4,-60 from GPSKJ\nCDMNPS is -224,+188 from BC\nJHWWWB is +137,+140 from VKSJBN\nFSV is -109,+86 from GHB\nMWJ is between FHQ and PBBJ\nTSPNF is between KMBNSC and CTMS\nHVNCH is -216,+330 from GSPD\nJSWT is +165,+365 from GC\nJJBP is between GP and RTT\nTQVF is -225,-89 from SCMBF\nMPTPRJ is between TPR and FGCV\nJRVV is between KNMR and TCMWKP\nPTRSD is between SDM and WPC\nPJSWMG is -62,-209 from MJFK\nKJKT is +122,-68 from TCKKF\nGVJ is between VJTSNG and KSTMHF\nQSVNM is between TVD and PV\nFBF is at 15411,12245\nCMCMTW is between WGGTV and RDDG\nBSNKF is +145,+270 from HHGD\nQQPPH is -107,-33 from NWNRQ\nMDMV is +207,+116 from NV\nVPJMK is at 14082,12165\nCMFJV is +84,-412 from DVHTV\nRKGK is between CHPGN and RJT\nPFJ is between BCRTJS and SDQW\nKWNRV is +21,+3 from RDKCBJ\nGWSNP is +233,-184 from FDVTR\nSCQH is between HTBNR and DMDTV\nTBBPG is -124,-270 from HKVHJ\nMNCGD is between VKSJBN and KK\nFC is between RSSDT and NMKPH\nPJF is +135,-379 from PP\nTWTWG is between STPBC and HPC\nVQ is between JNH and CGNDWV\nPMBFMP is -69,+130 from VJ\nM is between TQPRV and HNG\nMRMP is at 15706,12963\nRBBWG is +129,-363 from RCM\nRSS is -189,+341 from DJVJWF\nMFBJGK is -219,+307 from JQ\nQJHS is at 14341,12157\nTQ is between BCFK and GVT\nNRHW is +32,-43 from DHQK\nV is -122,-196 from NS\nBBRWS is +163,-62 from PJDKJ\nDJBDN is -293,+57 from CGM\nSMHJ is between QNJN and DN\nDGB is between PGGT and GQK\nCDN is between KPG and TPGRM\nFSFR is -124,+244 from PVFWT\nPNMR is +94,-203 from BRKM\nCWTS is -90,+11 from FCQTJH\nRJT is between WFRSJ and NWQP\nTGQD is between TDM and RKQDB\nGWSNP is +233,-184 from VTWT\nCJ is -321,-100 from VHGNBW\nDHFN is at 15229,13809\nJHWWWB is +137,+140 from TTS\nWSV is at 15099,12211\nVDJSSH is between NFJFPM and CCT\nQH is -304,-34 from QSQS\nQR is -2,-311 from RKG\nPVRF is between BRMC and KHR\nPVWSKJ is between CJBD and NJF\nRSSDT is between DHBVHF and GD\nRK is at 15212,11094\nNMN is between MRMWM and WD\nDT is between GVSM and VB\nSPTQP is between JTCPKJ and PFBHTR\nTRF is -62,+1 from JJBP\nH is -337,+18 from CWVPRJ\nTTMG is between VHMJJ and NKS\nFHSST is between TNSD and HMC\nSCWWR is between PFBHTR and DV\nPQ is -64,-144 from HSKM\nNVKBW is at 14447,11673\nG is -233,+100 from R\nWCPSTN is between GGQM and NSKF\nQWFW is -68,+112 from KV\nBHRSTT is between WHWBNK and QRMJM\nPPJGSK is -64,+324 from KTCWSJ\nQRMP is +174,+120 from SRBMT\nWPC is between GMQJGD and PV\nGRW is -91,-158 from CNWR\nHCMJT is between BS and KN\nMQJF is +333,+188 from NDN\nQWVW is between MG and PMKHSN\nHRNDMH is -204,-253 from FDVTR\nHVNCH is +32,+17 from DWV\nQCWS is +102,-138 from HTS\nKVPTNJ is at 16171,12274\nCDKR is between WWPJ and BFRSD\nDDNRCS is between DHBVHF and GD\nPGVK is between SGSTDB and MVQ\nQWNR is at 15054,13324\nQNJN is between DHQD and RDKCBJ\nJSJWV is at 14954,11926\nRNVSW is at 15478,11577\nCSWBSS is between MGS and PRJRPD\nTWVM is -50,-124 from PPVNF\nNBG is -193,+1 from TVQRFF\nNJ is -146,+142 from DQTVF\nNCVJ is +14,+109 from FF\nFQRMN is -64,-8 from CBKRJG\nPWS is at 15195,11385\nTRRJH is between WCPSTN and DMMV\nJVF is between TCMWKP and QG\nHTVRP is at 14659,11223\nKNSQ is between PDK and NM\nMHWDF is between KDNQVH and HKMPW\nWHQKM is +204,+100 from MGHB\nBFRSD is between HQWSB and JFBFD\nMS is between HKMPW and KDNQVH\nHDVPD is -416,-28 from WF\nDPHP is at 14635,11803\nFQQK is between TKD and DFNHNQ\nPBCRN is between DDNRCS and PPMDC\nQKNJPD is between NGVCGV and CMHDC\nTNVQM is +52,+18 from MW\nMWWQWH is -80,-298 from QS\nHTVWPN is -44,+115 from VBW\nBTDH is at 15034,12678\nBRMHP is between WSBK and TBCD\nVPHKHB is at 14442,12716\nQJMM is -146,-32 from GBPDJT\nBRMHP is between JN and TBCD\nVGJ is between SQPDTV and WKMJW\nFCKM is -40,-104 from NNTW\nPBP is -146,+142 from FV\nHVHRKD is +359,+138 from JRNQ\nRBPD is between QKM and RKG\nSFGM is at 14773,12248\nNH is between HVBH and QHNPHW\nQKSWNM is -193,-103 from NW\nHPP is between BJR and BCW\nMTDST is between RJV and MDJCC\nBJBTDS is between KS and GPR\nKCSFNS is +31,-216 from CN\nGGP is -72,-55 from SSR\nSSR is at 15419,12220\nWWFP is +87,+288 from BDQG\nBCFK is between GTKJ and TNGDVB\nKVPTNJ is +47,-128 from MVRHHP\nHV is between MHWDF and BJ\nMJP is +203,-4 from WMFH\nCVKV is between JPRJMG and HBVDF\nTMKTM is between BFHG and CQCDFW\nCVKV is at 15402,11586\nSMBSC is between DPWCH and MV\nGTKJ is +82,+94 from WJHJP\nKJKT is +122,-68 from SFGM\nFHKBKV is between QP and FHFQRN\nMRHB is +6,+274 from TD\nBP is between BJWH and V\nCVJ is -34,+8 from VCGVN\nCWVPRJ is +15,-159 from J\nWQWJ is at 15614,11779\nFSGC is -82,+299 from GPSKJ\nQP is between NGNG and FG\nWMFH is between KPG and CTMBM\nTJ is between TFH and BPNN\nMWM is between FSV and FD\nDJVJWF is at 15266,13137\nCBKRJG is -90,+201 from FSFR\nTBBPG is between PPVNF and HMV\nHP is between FPTR and CWTVJ\nMHB is +37,-61 from RJWWHC\nMKM is -294,-82 from NQKH\nBPBCHS is at 15715,10908\nHNHD is at 15878,13248\nSJV is -235,+6 from PRFBC\nCRBHFR is +38,-244 from TRRJH\nWWFP is between JFDPT and FDTK\nSQJJJD is between VRSQW and SS\nKWNRV is between HTPG and FJBTBF\nTNVRWG is at 14837,12272\nWP is at 14736,11246\nPJSWMG is between KTK and FWPH\nBPPPHJ is between QNSFN and RN\nTCGWM is +30,-152 from PPF\nCQVV is between VCKP and NTRR\nSGSTDB is at 15527,11647\nFTJR is between VRSN and VPWD\nTNVQM is +52,+18 from RJF\nSP is at 15519,11510\nVNH is between PFJ and JK\nNMKPH is between NNTW and NHS\nMJRH is -261,-282 from TGBMNN\nFWGMPT is between VMHJC and RDD\nNFJFPM is at 15110,11321\nSSTW is between VKBBC and CP\nKSTMHF is between QKQTGJ and GGW\nNVTN is -254,-31 from KS\nNS is +139,+307 from NP\nTKHKG is between CRF and MMSNGV\nSCWWR is between SGVCCD and DMWF\nVSBJJ is +146,-130 from SP\nTQVF is -130,+218 from VJTJ\nJPWDSS is +79,-71 from JHWJ\nRFVSRV is +165,+365 from GC\nFJGCK is between GJQ and PJMBK\nGBVCGC is between KJBRMQ and MSCTD\nMVQ is at 15663,12001\nMGNHJ is +346,+425 from MKWKM\nRJF is between FJBTBF and HTPG\nRCM is between MDRP and SJSRM\nQHJT is between JFDPT and FDTK\nJ is between NCSG and MR\nTGQD is between TDM and GTBPN\nHKBGDB is -192,+191 from VSBJJ\nMJV is -46,+83 from TDRMN\nQHP is between DMTRR and PB\nJR is between THMW and VPTBTK\nDBJD is -200,-169 from PDFK\nWCK is at 15802,13104\nRBPD is +225,-259 from TSGGP\nMB is between QJHS and CJRGD\nVPJMK is between MGKSHV and TVWR\nFMVQSR is +118,+79 from JBVW\nFDDJRD is -103,+150 from PPMDC\nBVF is +367,-102 from F\nVSSRKT is +211,+101 from DBNP\nTFK is between HTPGJ and BPJV\nHMC is +84,+56 from MBG\nCJQ is -340,-373 from TSHHK\nVR is between BPBCHS and DMKD\nPP is -102,+10 from PPQB\nMWHGQ is between NWH and DDNM\nJVKH is +224,+76 from GKNVHC\nTKCN is at 15477,11557\nBJMCFK is -130,-56 from FTJR\nTWVM is -77,+20 from QWVW\nNMM is +258,-99 from NGPWGS\nDJJM is -155,+278 from MJDF\nTVD is -51,-173 from VTVMF\nCWFHV is between VSRT and QQSBRN\nKVWF is at 15113,11527\nVFR is between WSM and VCMKQ\nBPJV is between WQWJ and HQFD\nSSDH is between JTGVN and NDDKSM\nHBDJR is between FSGC and QNNMJ\nFNQTWK is at 14399,12312\nGG is at 16125,11743\nGNH is between MFVRBJ and WKMJW\nGGP is between CJQ and QGW\nX is +34,+31 from MWK\nQJH is between FGGF and RJGFGR\nJBN is between SJF and CRF\nMD is between KVWF and HKBGDB\nFCKM is +37,-51 from RWK\nJBN is between SJF and MKWKM\nWVTV is +30,+172 from PDFK\nMWDPD is -185,-79 from QKJFR\nQH is -168,+119 from GSPD\nDWBGTB is +81,+45 from CNGKSR\nFVCMR is between SHFG and FVHRHV\nGGW is at 16035,11473\nQGPMD is -175,-195 from TV\nNVVBQS is -39,-17 from CDKR\nHJRGS is -108,-268 from S\nSHOVEL is between HC and H\nHQ is between KHJW and GN\nRDCQS is at 14853,11997\nBCS is -2,-132 from MRMP\nCMCMTW is between SWGVDV and VV\nTKRW is -141,-5 from VHRT\nDFNHNQ is -25,+284 from RTHG\nTJ is between TFH and QTVFV\nRTT is -210,-352 from FGCV\nJHVDS is +131,-87 from FH\nTW is between WF and MFVRBJ\nS is between VDJSSH and FSDSNB\nQTVFV is between HRVT and HM\nWRJJB is +76,-387 from HNHD\nPDQCG is -1,-52 from PJQWNB\nVRWHM is between QMN and SNKCD\nVFSFTK is +124,-384 from SVMDV\nVJKCT is +311,-80 from BFRGSC\nQVPFMJ is between BW and JVKH\nMP is at 14556,10907\nGVQDSN is between BFPNMF and KF\nQBGBWP is -293,+57 from CGM\nRD is -258,+99 from PKPBB\nVJTRG is between BWRD and RPSH\nDBJD is -200,-169 from QBGBWP\nRCVVSR is between DP and SHHN\nPNM is at 15268,10876\nMDRP is between FHQ and PBBJ\nQKQTGJ is at 15993,11455\nKTCWSJ is +47,+38 from JNVWJS\nTCGWM is +30,-152 from NSKF\nDT is between HKVHJ and GVSM\nCT is between SKK and RPB\nVPKVC is -129,+363 from BSC\nMW is between KQP and KBHSBR\nSFDH is at 15532,12391\nPSPTC is +66,+12 from KNMR\nCTF is between PGP and QQPPH\nWPWGSW is between SBMDB and JRNQ\nNSPB is -60,+216 from QQJMFM\nBK is at 14854,12992\nBF is -2,-31 from JWRVN\nJF is -171,-346 from SMJDW\nGKDBN is between PKPBB and NMM\nJVVNN is between KHVK and BKDDVR\nTTHRTD is at 14969,11710\nTRRJD is at 15526,12631\nFJGCK is between NVM and PJMBK\nCCT is at 15694,11763\nTW is between QM and MK\nGWCVF is between JQ and DRR\nVS is +352,-66 from VGWDCW\nCNWR is -217,-96 from NKD\nBFPNMF is between NGVCGV and CMHDC\nVNT is between QQPPH and GQK\nQN is at 15324,12301\nHV is between QGW and BJ\nJNVWJS is at 14665,11376\nVDFFT is +2,-158 from SNKCD\nPBR is between RCM and VPKVC\nQHQ is -111,+23 from FFJRQF\nFJP is -260,+233 from FVGCD\nFSBGB is +30,-69 from NDDKSM\nWJCMPS is -287,-362 from TPS\nBSF is +187,+104 from VJGJSF\nBVSJR is -172,-20 from WVV\nTC is -84,+412 from SKFG\nNFTNTT is +60,-216 from JPJHCD\nQWVW is between GPM and JBVCHK\nHKJFRT is +91,+204 from CR\nNHVKRC is between KTK and MNKWSS\nTCRCWQ is -84,-56 from TNSD\nBT is between MNKWSS and MDJCC\nTMKTM is -65,+14 from DK\nP is between TQ and NVKBW\nVFR is between FSNJ and GBPDJT\nVSSRKT is between KTK and FWPH\nBNM is at 16097,12187\nTJGG is at 15454,10923\nBPNN is between CR and VNT\nHPDW is -102,+138 from HJ\nWVV is between SMJDW and MJFK\nCDN is between SM and FFWTQC\nHPM is between NRHW and WCQ\nGWRGMV is at 15192,11363\nBWMQ is between GNVH and SMJDW\nPDK is +47,-128 from MVRHHP\nTDS is between GM and TCPJ\nFTRKT is between HJ and QCWS\nJGCM is +209,+181 from HJDBP\nK is between DDDNBS and MD\nDMK is +82,+39 from TCKKF\nNVM is at 15363,12767\nTTS is between DVHTV and TC\nFSBGB is +328,-101 from W\nJSJWV is between GCSFVR and SJH\nKNSQ is between NM and QJMRDP\nKN is between SKSFN and HDCRD\nRNVJGW is +352,-66 from VGWDCW\nFF is at 14813,11742\nJSBWB is between QCT and MTHQT\nTJK is +107,-101 from JD\nKMBNSC is +190,+289 from JFQV\nHPP is between SSGJS and HFM\nKPG is +218,+20 from QRMJM\nMJRH is between TGRTTJ and VDFFT\nSVKDK is -126,+171 from VHMJJ\nHQFD is at 15494,11523\nPPF is between RN and QNSFN\nNNGNDQ is -53,-104 from CWTS\nTQSDF is between RPSH and BWRD\nQJ is at 14699,12393\nDG is between QWTRK and WBM\nWHV is -290,+3 from MF\nSF is between MKMR and FDJVFK\nVT is between FGPM and CRRD\nVRSN is between VVF and CCDC\nB is at 15022,11020\nSTP is -63,-289 from NPQ\nQSVNM is between RDCQS and TVD\nTSDHJ is between FGCV and BKBVC\nFNQTWK is +350,-82 from VRQP\nJPKF is between FP and SKCWG\nHTGCG is between FGGF and RJGFGR\nTWTWG is between KKRVMC and HPC\nCN is +129,+286 from WRJJB\nWWF is between HPR and HCMJT\nDPMNGJ is +180,-191 from QHNPHW\nPCP is -193,-103 from NW\nGWCVF is between DRR and TM\nQP is between QJMM and VJKCT\nNSKF is between VKRC and QDJ\nMF is +37,-61 from RJWWHC\nJBC is at 15414,11544\nDWDWCQ is between MN and KJKT\nBJWH is +182,+0 from RKD\nVPTBTK is -68,+34 from CSJTCJ\nTTHRTD is +211,+101 from DBNP\nDHMHC is between JKNND and QHP\nQR is -2,-311 from PMKHSN\nJK is between PF and BTDH\nCDJWFF is -123,+5 from HGCVK\nJMSJ is between MDHBB and QJMRDP\nVB is between C and PJQWNB\nTWMT is -224,-76 from BW\nKFWTHT is +14,-261 from VFSFTK\nMR is -110,+296 from JPWDSS\nPVWSKJ is +379,+84 from JPKF\nTSHHK is at 15777,12390\nDKM is -94,+203 from DWDWCQ\nNQPRC is between CVB and GHB\nPF is at 15042,12692\nRSK is between GTT and VRG\nPMBFMP is between DNKJS and JF\nGJQ is -109,-148 from MWSB\nNNF is -262,+135 from DJJS\nSCDVD is between PTT and KWQS\nWJCMPS is +173,+185 from PVFWT\nNRJSJK is at 15252,12706\nDJBDN is -19,-13 from JC\nGCSFVR is -154,+81 from SDQW\nVSRT is -262,+238 from DM\nQVQN is between KKRVMC and QSQ\nGPR is between VNTJB and JHVGBW\nVJTRG is +104,+105 from FHSST\nTJK is +107,-101 from DVSNJ\nSS is between FK and SFDH\nCVJ is at 15207,12179\nVNH is between QVPS and HVHRKD\nBVSJR is -172,-20 from CH\nHJDBP is -225,-89 from SCMBF\nSHFG is at 16025,11653\nVRSQW is at 15644,11588\nGGQM is between SFTPK and JDPP\nQHQ is between FTMPJ and TSDHJ\nRMRBKF is between VGTQ and HJRGS\nPPM is -61,+20 from VS\nCWTVJ is between NGPWGS and RD\nGN is between FRN and GGP\nBBV is between WKTHK and QFTM\nDSKQ is +194,-50 from WHV\nCDMNPS is -224,+188 from QWWH\nHWJDMK is between MP and GWRGMV\nFPTR is between DKM and BRKM\nQGPMD is between CKCT and RGN\nKW is between WWFP and KBPC\nRSS is -44,+115 from VBW\nBTJCFC is -0,+181 from SSDH\nTD is -183,-89 from WGP\nWBM is between RWMSKT and GKK\nFH is -234,+137 from RFDQKG\nVGTQ is -48,-41 from JHVDS\nBRCK is -29,+7 from HW\nMB is between SDBHRK and CJRGD\nPJF is +135,-379 from DNKJS\nHDCRD is between GGS and QDDK\nJM is +98,-232 from PJF\nHT is +124,+254 from VJBTMD\nVJTSNG is between STNFJ and TCMB\nCT is between WWQNPT and WHQKM\nVMKGRH is between VPTBTK and HDRN\nGTT is +134,-5 from JFVQF\nT is at 15493,10908\nPBR is +328,-101 from W\nDPWCH is at 14242,11955\nTRRJD is between HTBNR and DMDTV\nDGB is -125,-66 from HQWSB\nJGCM is +209,+181 from PMKHSN\nPTRSD is between SDM and WWRBRN\nQWNR is +204,+100 from MGHB\nBQD is between SJC and STPBC\nPVRF is between KHR and VPHKHB\nMJ is -209,+41 from WPTD\nNBG is -193,+1 from VCGVN\nTKD is -159,-119 from TFK\nNP is -94,-123 from N\nHNG is +143,-154 from FVCMR\nRNVJGW is between SDPJTJ and RWMSKT\nMDRP is between BHCB and FBF\nWWF is -261,-282 from TGBMNN\nDQQNB is +5,-344 from PBP\nSPTQP is between HH and QNNMJ\nTCPJ is at 14745,11872\nPBCGD is between KB and WMQJWS\nHHC is +98,-74 from DQQNB\nHT is between CTMS and KMBNSC\nVRWHM is +26,-216 from KVVN\nCB is -195,-354 from HPM\nQRHTTD is between CMFJV and SKFG\nGVT is +49,-166 from WP\nNMN is between RPB and MRMWM\nFMVQSR is +118,+79 from JFM\nWJHJP is +215,-37 from HTVRP\nFHT is -199,-263 from SM\nVRKK is between HHNB and DMVT\nJHWJ is -108,+158 from KMDBFH\nJBVW is +145,+270 from HHGD\nPR is between NJF and CJBD\nKHVK is between QPR and RSW\nDG is between QRHTTD and QWTRK\nJSDJRN is between SHHN and MTHQT\nJFM is between JD and QHJT\nFBVQ is -134,+5 from VRG\nFGPM is between JQD and BJD\nNWBH is +62,-4 from HVBH\nTMQ is between HHC and DBNM\nKQP is -17,-164 from BGD\nPWS is between FWGMPT and RK\nBC is between DV and PFBHTR\nKJR is -68,+34 from CSJTCJ\nJSWT is at 16027,11597\nRCR is at 15411,12086\nFFJRQF is between NGNG and FG\nVHHNRG is +62,+116 from PDDV\nFTRKT is at 15418,11714\nBTJCFC is -0,+181 from PS\nDMKD is between PNM and B\nCRRD is -153,-185 from KHJW\nDJJM is between GKNVHC and TWMT\nHP is between SMHJ and PDQCG\nHKJFRT is +91,+204 from WSBK\nVKBBC is between GQVQR and FSNJ\nTK is between SMTPNG and FT\nKVVN is at 15106,11981\nJQD is +12,+54 from BFRSD\nQMN is -2,+158 from TGRTTJ\nCRBHFR is +38,-244 from BBBR\nDDKTFJ is -90,-192 from MBSRBQ\nPS is -68,+112 from KV\nPQ is -64,-144 from HW\nPPM is at 14984,11397\nSSGJS is +149,-87 from MGPB\nMDSGD is +2,-120 from TTMG\nHPTH is between GTCDBR and VBRN\nBDMN is at 16078,11581\nBKDDVR is at 15353,12701\nDHFN is +123,+68 from DMDQ\nQKJFR is between CSWBSS and CH\nJVF is between QWWH and QG\nQS is +264,-184 from WSV\nTPR is +210,+352 from GP\nSSTW is between QNTGV and VKBBC\nBFDJS is between VR and JBC\nGNVH is at 15035,13474\nVP is -71,+90 from HPF\nBN is -125,-66 from HQWSB\nFJP is -260,+233 from MWK\nBJMCFK is -130,-56 from QSQ\nVRKK is between WMFH and HHNB\nHVBH is -180,+191 from NK\nGTCDBR is between FQQK and SQJJJD\nFDJVFK is between WFRSJ and NWQP\nWKMJW is between JNDH and HDRN\nJMSJ is -229,-79 from BNM\nMDSGD is +2,-120 from RFVSRV\nKB is between NCB and NJ\nWVTV is +30,+172 from BN\nVGJ is between NNGNDQ and SQPDTV\nBSD is between WPQDVF and FWVVK\nMJ is +81,+45 from CNGKSR\nCQVV is between PT and MFVRBJ\nTQPRV is -27,+135 from VDMM\nDHQD is -54,-67 from QVQN\nDDNM is at 14188,11864\nBCRTJS is +154,-81 from SJH\nBPPPHJ is +154,+308 from TSGGP\nFV is +15,-262 from JVVNN\nJDPP is +32,+17 from DWV\nJJBP is between BGD and TMGTWK\nHMV is between HRVT and HM\nSVV is between NVKNPF and NR\nNH is between SMTPNG and FT\nWMQJWS is between HWJDMK and TJGG\nFSDSNB is at 15544,11600\nHMC is between QMGWK and GTBPN\nC is +1,+52 from SMHJ\nGRW is -262,+238 from DM\nTC is -101,-113 from BSHJT\nMRHB is between NSPB and JPJHCD\nHNGJJ is -237,-94 from BBRWS\nVQ is at 15591,12147\nQNTGV is between RNVJGW and MRRM\nFFWTQC is +199,+263 from DH\nSF is between WPWGSW and MKMR\nPGGT is -287,-362 from TPS\nMS is between DMWF and SGVCCD\nVT is between MNCGD and HCMJT\nSCDVD is between HTGCG and PTT\nQ is +237,+94 from SFR\nNCB is between D and PPJGSK\nRSPRQ is between RKQDB and QVKJPC\nQN is -38,-113 from KFWKRS\nHTVWPN is -79,+85 from JCKDP\nPSPTC is +66,+12 from DMK\nJBVCHK is -251,+349 from WSM\nCJ is between DJJS and MJM\nJN is between DP and SHHN\nHH is at 14808,13655\nWPTD is between HBVDF and JPRJMG\nRTHG is +55,+5 from PGVK\nGKDBN is between FP and SKCWG\nTDRMN is at 15461,10814\nNVKNPF is -160,+250 from HDRN\nNHS is +40,+104 from TCQ\nTMGTWK is between HHGD and BWW\nFVHRHV is at 15909,11489\nKWC is -19,-13 from JC\nPB is between PBCGD and MHPJ\nPQNJ is +424,+91 from RMRBKF\nKJSF is between PBCRN and CGNDWV\nFCQTJH is between BBBR and TKHKG\nTKRW is -141,-5 from MHB\nRCVVSR is -31,+5 from JRVV\nNCSG is between BVF and KMD\nDBNM is +418,+236 from DHMHC\nTMGTWK is +17,+164 from KBHSBR\nHC is +55,+168 from TMQ\nFK is at 15600,12105\nNKS is +126,-171 from FHKBKV\nHTPGJ is -76,-67 from DBQP\nQWFW is at 14525,13044\nQNJN is between PRJRPD and MGS\nTCMB is at 15751,11347\nVP is -71,+90 from RKGK\nKW is between CWFHV and KBPC\nQKNJPD is at 14472,13116\nNVTN is between NPQ and JSBWB\nPGP is between MGPB and BSNKF\nHRNDMH is -204,-253 from DPHP\nDDDNBS is between BSF and PQNJ\nQVKJPC is between HBRSGR and SNBR\nGNVH is between FHT and DH\nSSNJW is between ND and JQ\nWHWBNK is -218,-20 from TPGRM\nKN is at 15332,11491\nNRVFQF is -287,-168 from PKM\nSVV is between SWGVDV and VV\nCKCT is between VD and BPGRK\nRNVSW is between GKK and TKCN\nDBQP is at 15922,11652\nHRPHHP is between JHVGBW and DMDQ\nKK is between RDD and VMHJC\nPHH is -2,-31 from JWRVN\nNWH is between FCKM and TCQ\nBQD is between SJC and HPF\nVNTJB is between DHQK and SGM\nRSK is at 15431,13109\nMGNHJ is +346,+425 from SCQH\nMJV is -46,+83 from TQSDF\nQRMP is +174,+120 from DMMV\nSBMDB is -359,-138 from QVPS\nTVWR is -308,+171 from FWVVK\nQKM is -228,+33 from TSGHV\nSKSFN is at 15503,11421\nQQSBRN is between NTRR and VCKP\nMRRM is at 15249,11493\nKMDBFH is -28,+112 from M\nWD is between QDDK and GGS\nFQRMN is between PBBJ and SPQS\nNQPRC is between CQCDFW and BFHG\nBT is between DWDWCQ and PNMR\nFQRMN is at 13457,12623\nQDJ is between KT and KHGPT\nVDMM is at 16147,11744\nKJDT is -5,-117 from CB\nDSKQ is +194,-50 from PT\nHSBQS is between CGNDWV and JNH\nBRCK is -29,+7 from STP\nHSBQS is -130,+218 from VJTJ\nVCMKQ is +251,-349 from GPM\nRH is between SSF and VDMWCK\nFSGC is -82,+299 from QJH\nJVWCCW is at 14597,12608\nKJDT is -5,-117 from VRQP\nVTWT is between QQJMFM and NFTNTT\nPDDV is -65,+14 from DK\nKJBRMQ is +243,-316 from CP\nWFM is at 14641,11891\nRKD is at 15721,12760\nBHCB is between WFM and NRM\nMTDST is between RJV and KJHVM\nTNGDVB is at 14662,11524\nQSQS is between GTCGH and MDHBB\nMWDPD is -185,-79 from MBSRBQ\nBSD is +114,-293 from KWC";
}
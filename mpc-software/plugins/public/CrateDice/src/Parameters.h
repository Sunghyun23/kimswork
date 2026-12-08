// Stable first69parameters retained. UI/commands append only. MIT.
#pragma once
#include "mpc_plugin.h"
#include "Core.h"
#include "Repeat.h"
namespace crate {
inline constexpr const char* keyboard="ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 -_";
enum Id { View=69,DetailLevel,DetailTune,DetailDecay,DetailRole,DetailSource,SamplePick,Pulse,KitTitle,Status,SourceInfo,Row0,RowEnd=Row0+8,Sample0=RowEnd,SampleEnd=Sample0+16,Role0=SampleEnd,RoleEnd=Role0+16,Wave0=RoleEnd,WaveEnd=Wave0+256,SelectedTitle=WaveEnd,SelectedSample,Path0,Path1,Path2,RowPosition,BrowserCursor,CanRoll,Dirty,Busy,NamePosition,NameCharacter,PadLayout,CommandStart,LibraryOpen=CommandStart,LoadOpen,SaveOpen,ExportOpen,Close,Up,Previous,Next,UseFolder,Roots,Audition,SamplePrevious,SampleNext,SampleOpen,SourceOpen,Rescan,IncludeSamples,SaveNow,SaveAs,ExportNow,Destination,NameBack,NameClear,OpenCursor,RemoveRow0,RemoveRowEnd=RemoveRow0+8,OpenRow0=RemoveRowEnd,OpenRowEnd=OpenRow0+8,Key0=OpenRowEnd,KeyEnd=Key0+39,SourceEnabled0=KeyEnd,SourceEnabledEnd=SourceEnabled0+8,Q0=SourceEnabledEnd,QEnd=Q0+4,AllSamples=QEnd,RoleFrame0=AllSamples+1,RoleFrameEnd=RoleFrame0+16,CursorRow=RoleFrameEnd,RowCount,RepeatEnabled,RepeatRate,RepeatSwing,RepeatAccent,RepeatHumanize,QB0,QBEnd=QB0+4,PadRepeat0=QBEnd,PadRepeatEnd=PadRepeat0+80,Activity0=PadRepeatEnd,ActivityEnd=Activity0+16,PatternRule0=ActivityEnd,PatternRuleEnd=PatternRule0+4,PatternDivision=PatternRuleEnd,PatternSwing,PatternTempo,PatternFollow,PatternPreview,PatternSeed,PatternRoll,PatternStep,PatternCell0,PatternCellEnd=PatternCell0+64,PatternHumanize=PatternCellEnd,PatternAccent,PatternExport,PatternMode,PatternPad0,PatternPadEnd=PatternPad0+80,PatternEnabledProxy=PatternPadEnd,PatternLockProxy,PatternQA0,PatternQAEnd=PatternQA0+4,PatternDivisionProxy=PatternQAEnd,PatternMini0,PatternMiniEnd=PatternMini0+128,PatternSelectedCell0=PatternMiniEnd,PatternSelectedCellEnd=PatternSelectedCell0+16,PatternLength0=PatternSelectedCellEnd,PatternLengthEnd=PatternLength0+16,PatternLengthProxy=PatternLengthEnd,PatternBar,EditorData0,EditorDataEnd=EditorData0+1024,EditorPage=EditorDataEnd,EditorStep,EditorBank,EditorVelocity,EditorNudge,EditorChance,EditorRatchet,EditorRowSelect0,EditorRowSelectEnd=EditorRowSelect0+4,EditorTap0=EditorRowSelectEnd,EditorTapEnd=EditorTap0+64,EditorRowLength0=EditorTapEnd,EditorRowLengthEnd=EditorRowLength0+4,EditorRowLock0=EditorRowLengthEnd,EditorRowLockEnd=EditorRowLock0+4,EditorCell0=EditorRowLockEnd,EditorCellEnd=EditorCell0+64,EditorTitle0=EditorCellEnd,EditorTitleEnd=EditorTitle0+4,EditorContext=EditorTitleEnd,EditorCycle,EditorCopy,EditorClear,EditorPaste,PatternDensity0,PatternDensityEnd=PatternDensity0+32,PatternDensityProxy=PatternDensityEnd,PatternRollProxy,SelectedAux,PatternOwner0,PatternOwnerEnd=PatternOwner0+16,SampleRoll0=PatternOwnerEnd,SampleRollEnd=SampleRoll0+16,LaneRoll0=SampleRollEnd,LaneRollEnd=LaneRoll0+16,OwnSeed0=LaneRollEnd,OwnSeedEnd=OwnSeed0+16,PadFx0=OwnSeedEnd,PadFxEnd=PadFx0+64,NormalizeProxy=PadFxEnd,NormalizeToggle,MainBank,MasterComp,MasterDist,MasterDust,MasterRoom,MasterClip,ShowExport,ExportWav,OutputProxy,PadDist0,PadDistEnd=PadDist0+16,PadDistProxy=PadDistEnd,PadDistMode0,PadDistModeEnd=PadDistMode0+16,PadDistModeProxy=PadDistModeEnd,MasterDistMode,BreakLength,BreakTarget,BreakEvery,BreakPosition,BreakHold,BreakActive,BreakSeed,BreakTrackLength,BreakTrackGap,BreakTrackCount,BreakTrackPlacement,BreakTrackOn,BreakTrackLock,BreakEditor,BreakRoll,BreakSteps0,BreakStepsEnd=BreakSteps0+64,BreakTap0=BreakStepsEnd,BreakTapEnd=BreakTap0+16,BreakCell0=BreakTapEnd,BreakCellEnd=BreakCell0+16,BreakPageCmd0=BreakCellEnd,BreakPageCmdEnd=BreakPageCmd0+5,BreakPageLit0=BreakPageCmdEnd,BreakPageLitEnd=BreakPageLit0+5,BreakContext=BreakPageLitEnd,FillLength,FillAmount,FillTarget,FillSeed,FillLock,FillRoll,FillEditor,FillPage,FillContext,GrooveRule,GrooveBank,GrooveHome,LaneVariation0,LaneVariationEnd=LaneVariation0+16,ExportProject=LaneVariationEnd,ProjectForm,ExportFormat,Count };
inline bool command(int i){return i==ExportProject||i==GrooveHome||i==FillRoll||i==FillPage||i==BreakRoll||(i>=BreakTap0&&i<BreakTapEnd)||(i>=BreakPageCmd0&&i<BreakPageCmdEnd)||i==NormalizeToggle||i==ShowExport||i==ExportWav||(i>=SampleRoll0&&i<LaneRollEnd)||(i>=CommandStart&&i<KeyEnd&&i!=IncludeSamples)||i==PatternRoll||i==PatternExport||i==EditorPaste||i==EditorCopy||i==EditorClear||(i>=EditorRowSelect0&&i<EditorRowSelectEnd)||(i>=EditorTap0&&i<EditorTapEnd);}
inline void appendParams(mpc::Plugin& p){
 auto add=[&](mpc::Param x){x.automatable=false;p.addParam(x);};
 add(mpc::choiceParam("ui_view","View",{"Main","Folders","Sources","Samples","Load Kit","Save Kit","Export","Roles","Pad Source","Export Type"}));
 add(mpc::floatParam("detail_level","Pad Level",-60,6,-6,"dB",1));add(mpc::floatParam("detail_tune","Pad Tune",-24,24,0,"st",1));add(mpc::floatParam("detail_decay","Pad Decay",5,16000,2000,"ms",0));
 std::vector<std::string> roles;for(int i=0;i<16;++i)roles.emplace_back(names[i]);add(mpc::choiceParam("detail_role","Pad Role",roles,1));
 add(mpc::intParam("detail_source","Pad Source",0,32,0));add(mpc::intParam("sample_pick","Sample",0,65535,0));
 auto text=[&](const std::string&id,const std::string&name){add(mpc::intParam(id.c_str(),name.c_str(),0,1023,0));};
 text("ui_pulse","Refresh");text("kit_title","Kit Name");text("status","Status");text("source_info","Sources");
 for(int i=0;i<8;++i)text("row_"+std::to_string(i),"Row "+std::to_string(i+1));
 for(int i=0;i<16;++i)text("sample_name_"+std::to_string(i),"Sample "+std::to_string(i+1));
 for(int i=0;i<16;++i)text("pad_role_"+std::to_string(i),"Role "+std::to_string(i+1));
 for(int i=0;i<256;++i)add(mpc::floatParam(("wave_"+std::to_string(i)).c_str(),("Wave "+std::to_string(i)).c_str(),0,1,0));
 text("selected_title","Selected Pad");text("selected_sample","Sample Name");text("path_0","Path 1");text("path_1","Path 2");text("path_2","Path 3");text("row_position","Position");add(mpc::intParam("browser_cursor","Browser Item",0,65535,0));
 add(mpc::boolParam("can_roll","Can Roll",false));add(mpc::boolParam("kit_dirty","Modified",false));add(mpc::boolParam("busy","Busy",false));add(mpc::intParam("name_position","Name Position",0,23,0));add(mpc::intParam("name_character","Name Letter",0,38,0));add(mpc::choiceParam("pad_layout","Pad Notes",{"C Major","Chromatic"},0));
 const char* names[]={"Library","Load Kit","Save Kit","Export XPM","Back","Up","Previous","Next","Use Folder","Drives","Audition","Sample Prev","Sample Next","Choose Sample","Pad Sources","Rescan","With Samples","Save","Save As","Export","Output Folder","Backspace","Clear Name","Open Item"};
 for(int i=0;i<24;++i)add(mpc::boolParam(("action_"+std::to_string(i)).c_str(),names[i],false));
 for(int i=0;i<8;++i)add(mpc::boolParam(("remove_row_"+std::to_string(i)).c_str(),("Remove Row "+std::to_string(i+1)).c_str(),false));
 for(int i=0;i<8;++i)add(mpc::boolParam(("open_row_"+std::to_string(i)).c_str(),("Open Row "+std::to_string(i+1)).c_str(),false));
 for(int i=0;i<39;++i)add(mpc::boolParam(("key_"+std::to_string(i)).c_str(),("Key "+std::to_string(i)).c_str(),false));
 for(int i=0;i<8;++i)add(mpc::boolParam(("source_on_"+std::to_string(i)).c_str(),("Source On "+std::to_string(i+1)).c_str(),false));
 add(mpc::intParam("q_sample","Sample / Item",0,65535,0));add(mpc::floatParam("q_level","Level",-60,6,-6,"dB",1));add(mpc::floatParam("q_tune","Tune",-24,24,0,"st",1));add(mpc::floatParam("q_decay","Decay",5,16000,2000,"ms",0));
 add(mpc::boolParam("all_samples","Show All Samples",false));
 for(int i=0;i<16;++i)add(mpc::intParam(("role_frame_"+std::to_string(i)).c_str(),("Role Frame "+std::to_string(i+1)).c_str(),0,15,0));
 add(mpc::intParam("cursor_row","Cursor Row",0,7,0));add(mpc::intParam("row_count","Row Count",0,8,0));
 add(mpc::boolParam("repeat_enabled","Repeat",false));
 std::vector<std::string> divisions;for(const auto&d:repeatDivisions)divisions.emplace_back(d.name);
 add(mpc::choiceParam("repeat_rate","Repeat Rate",divisions,6));add(mpc::floatParam("repeat_swing","Repeat Swing",0,100,0,"%",0));add(mpc::floatParam("repeat_accent","Repeat Accent",0,100,25,"%",0));add(mpc::floatParam("repeat_humanize","Repeat Humanize",0,100,0,"%",0));
 add(mpc::choiceParam("q_repeat_rate","Rate",divisions,6));add(mpc::floatParam("q_repeat_swing","Pan",0,100,0,"%",0));add(mpc::floatParam("q_repeat_accent","Filter",0,100,25,"%",0));add(mpc::floatParam("q_repeat_humanize","Room Send",0,100,0,"%",0));
 for(int i=0;i<16;++i){auto n=std::to_string(i+1);add(mpc::boolParam(("pad_repeat_"+n).c_str(),("Pad Repeat "+n).c_str(),false));add(mpc::choiceParam(("pad_rate_"+n).c_str(),("Pad Rate "+n).c_str(),divisions,6));add(mpc::floatParam(("pad_swing_"+n).c_str(),("Pad Swing "+n).c_str(),0,100,0,"%",0));add(mpc::floatParam(("pad_accent_"+n).c_str(),("Pad Accent "+n).c_str(),0,100,25,"%",0));add(mpc::floatParam(("pad_humanize_"+n).c_str(),("Pad Humanize "+n).c_str(),0,100,0,"%",0));}
 for(int i=0;i<16;++i)add(mpc::boolParam(("pad_activity_"+std::to_string(i)).c_str(),("Pad Activity "+std::to_string(i+1)).c_str(),false));
 const char*ruleNames[]={"Kick Rule","Snare Rule","Hat Rule","Perc Rule"};const char*ruleIds[]={"pattern_kick_rule","pattern_snare_rule","pattern_hat_rule","pattern_perc_rule"};for(int i=0;i<4;++i)add(mpc::choiceParam(ruleIds[i],ruleNames[i],{"Off","Sparse","Groove","Busy"},i==3?1:2));
 add(mpc::choiceParam("pattern_division","Hat Division",divisions,3));add(mpc::floatParam("pattern_swing","Pattern Swing",0,65,15,"%",0));add(mpc::floatParam("pattern_tempo","Preview BPM",40,240,100,"BPM",0));
 add(mpc::boolParam("pattern_follow","Follow Host",true));add(mpc::boolParam("pattern_preview","Pattern Preview",false));add(mpc::intParam("pattern_seed","Pattern Seed",1,1000000,1));add(mpc::boolParam("pattern_roll","Roll Pattern",false));add(mpc::intParam("pattern_step","Pattern Step",0,16,0));
 for(int i=0;i<64;++i)add(mpc::boolParam(("pattern_cell_"+std::to_string(i)).c_str(),("Pattern Cell "+std::to_string(i)).c_str(),false));
 add(mpc::floatParam("pattern_humanize","Pattern Humanize",0,100,0,"%",0));add(mpc::floatParam("pattern_accent","Pattern Accent",0,100,100,"%",0));add(mpc::boolParam("pattern_export","Export MIDI",false));
 add(mpc::choiceParam("pattern_mode","Pattern Mode",{"4 Part","16 Pad"},1));
 for(int i=0;i<16;++i){auto n=std::to_string(i+1);add(mpc::boolParam(("pattern_pad_on_"+n).c_str(),("Pattern Pad On "+n).c_str(),i==0||i==1));add(mpc::boolParam(("pattern_pad_lock_"+n).c_str(),("Pattern Pad Lock "+n).c_str(),false));add(mpc::choiceParam(("pattern_pad_rule_"+n).c_str(),("Pattern Pad Rule "+n).c_str(),{"Off","Sparse","Groove","Busy"},2));add(mpc::intParam(("pattern_pad_seed_"+n).c_str(),("Pattern Pad Seed "+n).c_str(),1,1000000,1));add(mpc::choiceParam(("pattern_pad_division_"+n).c_str(),("Pattern Pad Division "+n).c_str(),divisions,i>=12?0:3));}
 add(mpc::boolParam("pattern_on_proxy","Selected Pattern On",false));add(mpc::boolParam("pattern_lock_proxy","Selected Pattern Lock",false));
 for(int i=0;i<4;++i)add(mpc::floatParam(("pattern_rule_q_"+std::to_string(i)).c_str(),("Pattern Rule Q "+std::to_string(i+1)).c_str(),0,1,0));
 add(mpc::choiceParam("pattern_division_proxy","Pattern Division",divisions,3));
 for(int i=0;i<128;++i)add(mpc::boolParam(("pattern_mini_"+std::to_string(i)).c_str(),("Pattern Mini "+std::to_string(i)).c_str(),false));
 for(int i=0;i<16;++i)add(mpc::boolParam(("selected_pattern_cell_"+std::to_string(i)).c_str(),("Selected Pattern Cell "+std::to_string(i)).c_str(),false));

 for(int i=0;i<16;++i)add(mpc::choiceParam(("pattern_length_"+std::to_string(i)).c_str(),("Pattern Length "+std::to_string(i+1)).c_str(),{"1 Bar","2 Bars","4 Bars","3 Bars"},0));
 add(mpc::choiceParam("pattern_length_proxy","Selected Length",{"1 Bar","2 Bars","4 Bars","3 Bars"},0));add(mpc::choiceParam("pattern_bar","View Bar",{"1","2","3","4","5","6","7","8","9","10","11","12"},0));


 for(int i=0;i<1024;++i)add(mpc::intParam(("editor_data_"+std::to_string(i)).c_str(),("Step Data "+std::to_string(i)).c_str(),0,8388607,0));
 add(mpc::choiceParam("editor_page","Pad Page",{"1-4","5-8","9-12","13-16"},0));add(mpc::intParam("editor_step","Edit Step",0,15,0));add(mpc::choiceParam("editor_bank","Edit Bank",{"Step","Groove","Lane","More"},0));
 add(mpc::intParam("editor_velocity","Velocity",1,127,96));add(mpc::intParam("editor_nudge","Nudge",-50,50,0));add(mpc::intParam("editor_chance","Chance",0,100,100));add(mpc::choiceParam("editor_ratchet","Ratchet",{"1x","2x","3x","4x","6x","8x"},0));
 for(int i=0;i<4;++i)add(mpc::boolParam(("editor_row_"+std::to_string(i)).c_str(),("Select Lane "+std::to_string(i)).c_str(),false));
 for(int i=0;i<64;++i)add(mpc::boolParam(("editor_tap_"+std::to_string(i)).c_str(),("Edit Cell "+std::to_string(i)).c_str(),false));
 for(int i=0;i<4;++i)add(mpc::choiceParam(("editor_length_"+std::to_string(i)).c_str(),("Lane Length "+std::to_string(i)).c_str(),{"1 Bar","2 Bars","4 Bars","3 Bars"},0));
 for(int i=0;i<4;++i)add(mpc::boolParam(("editor_lock_"+std::to_string(i)).c_str(),("Lane Lock "+std::to_string(i)).c_str(),false));
 for(int i=0;i<64;++i)add(mpc::floatParam(("editor_cell_"+std::to_string(i)).c_str(),("Cell Level "+std::to_string(i)).c_str(),0,1,0));
 for(int i=0;i<4;++i)text("editor_title_"+std::to_string(i),"Lane Title "+std::to_string(i));text("editor_context","Edit Context");text("editor_cycle","Cycle Length");add(mpc::boolParam("editor_copy","Copy Bar",false));add(mpc::boolParam("editor_clear","Clear Bar",false));
 add(mpc::boolParam("editor_paste","Paste Bar",false));
 for(int i=0;i<16;++i){auto n=std::to_string(i+1);add(mpc::intParam(("pattern_density_"+n).c_str(),("Lane Density "+n).c_str(),0,100,i>=12?25:i>=8?45:i==2||i==6?85:60));add(mpc::intParam(("pattern_roll_amount_"+n).c_str(),("Lane Roll "+n).c_str(),0,100,20));}
 add(mpc::intParam("selected_density","Density",0,100,60));add(mpc::intParam("selected_roll_amount","Roll Amount",0,100,20));add(mpc::boolParam("selected_aux","Auxiliary Lane",false));
 for(int i=0;i<16;++i)add(mpc::intParam(("pattern_owner_"+std::to_string(i)).c_str(),("Locked Lane Windows "+std::to_string(i)).c_str(),0,65535,0));
 for(int i=0;i<16;++i)add(mpc::boolParam(("roll_sample_"+std::to_string(i+1)).c_str(),("Roll Sample "+std::to_string(i+1)).c_str(),false));
 for(int i=0;i<16;++i)add(mpc::boolParam(("roll_lane_"+std::to_string(i+1)).c_str(),("Roll Lane "+std::to_string(i+1)).c_str(),false));
 for(int i=0;i<16;++i)add(mpc::boolParam(("own_seed_"+std::to_string(i+1)).c_str(),("Individual Seed "+std::to_string(i+1)).c_str(),false));
 for(int i=0;i<16;++i){auto n=std::to_string(i+1);add(mpc::floatParam(("pan_"+n).c_str(),("Pad Pan "+n).c_str(),-100,100,0,"%",0));add(mpc::floatParam(("filter_"+n).c_str(),("Pad Filter "+n).c_str(),0,100,0,"%",0));add(mpc::floatParam(("send_"+n).c_str(),("Pad Send "+n).c_str(),0,100,100,"%",0));add(mpc::boolParam(("normalize_"+n).c_str(),("Pad Normalize "+n).c_str(),false));}
 add(mpc::boolParam("normalize_proxy","Normalized",false));add(mpc::boolParam("normalize_toggle","Normalize",false));add(mpc::choiceParam("main_bank","Main Bank",{"Sound","Play FX","Master FX","Output"}));
 add(mpc::floatParam("master_compress","Compress",0,100,0,"%",0));add(mpc::floatParam("master_distortion","Distortion",0,100,0,"%",0));add(mpc::floatParam("master_dust","Dust",0,100,0,"%",0));add(mpc::floatParam("master_room","Room",0,100,0,"%",0));add(mpc::floatParam("master_clipper","Clipper",0,100,0,"%",0));add(mpc::boolParam("export_menu","Export Menu",false));add(mpc::boolParam("export_wav","Export WAV",false));
 add(mpc::floatParam("output_proxy","Output",-60,0,-6,"dB",1));
 for(int i=0;i<16;++i)add(mpc::floatParam(("pad_distortion_"+std::to_string(i+1)).c_str(),("Pad Distortion "+std::to_string(i+1)).c_str(),0,100,0,"%",0));
 add(mpc::floatParam("selected_pad_distortion","Pad Dist",0,100,0,"%",0));
 for(int i=0;i<16;++i)add(mpc::choiceParam(("pad_distortion_type_"+std::to_string(i+1)).c_str(),("Pad Dist Type "+std::to_string(i+1)).c_str(),{"Soft","Hard","Fold"}));
 add(mpc::choiceParam("selected_pad_distortion_type","Pad Dist Type",{"Soft","Hard","Fold"}));
 add(mpc::choiceParam("master_distortion_type","Master Dist Type",{"Soft","Hard","Fold"}));
 add(mpc::choiceParam("break_length","Break Length",{"Off","1/16 beat","1/8 beat","1/4 beat","1/2 beat","1 beat"},0));
 add(mpc::choiceParam("break_target","Break Target",{"All drums","Kick + Snare","Hats + Perc"},0));
 add(mpc::choiceParam("break_every","Break Every",{"Every bar","2 bars","4 bars"},2));
 add(mpc::choiceParam("break_position","Break Position",{"Bar end","Random"},0));
 add(mpc::boolParam("break_hold","Break Hold",false));add(mpc::boolParam("break_active","Break Active",false));
 add(mpc::intParam("break_seed","Break Seed",1,1000000,1));
 add(mpc::choiceParam("break_track_length","Break Phrase",{"1 Bar","2 Bars","4 Bars","3 Bars"},0));
 add(mpc::intParam("break_track_gap","Break Gap Steps",1,4,2));add(mpc::intParam("break_track_count","Break Gaps",1,4,1));
 add(mpc::choiceParam("break_track_placement","Break Placement",{"Phrase End","Random"},0));
 add(mpc::boolParam("break_track_on","Break Lane On",false));add(mpc::boolParam("break_track_lock","Break Lane Lock",false));
 add(mpc::boolParam("break_editor","Break Editor",false));add(mpc::boolParam("break_roll","Roll Break",false));
 for(int i=0;i<64;++i)add(mpc::boolParam(("break_step_"+std::to_string(i)).c_str(),("Break Step "+std::to_string(i+1)).c_str(),false));
 for(int i=0;i<16;++i)add(mpc::boolParam(("break_tap_"+std::to_string(i)).c_str(),("Break Tap "+std::to_string(i)).c_str(),false));
 for(int i=0;i<16;++i)add(mpc::boolParam(("break_cell_"+std::to_string(i)).c_str(),("Break Cell "+std::to_string(i)).c_str(),false));
 for(int i=0;i<5;++i)add(mpc::boolParam(("break_page_cmd_"+std::to_string(i)).c_str(),("Rhythm Page "+std::to_string(i)).c_str(),false));
 for(int i=0;i<5;++i)add(mpc::boolParam(("break_page_lit_"+std::to_string(i)).c_str(),("Rhythm Page Lit "+std::to_string(i)).c_str(),false));
 text("break_context","Break Context");
 add(mpc::choiceParam("end_fill_length","End Fill",{"Off","Last 1/2 Beat","Last 1 Beat","Last 2 Beats"},0));
 add(mpc::choiceParam("end_fill_amount","Fill Amount",{"Sparse","Medium","Busy"},0));
 add(mpc::choiceParam("end_fill_target","Fill Instruments",{"Snare","Hats + Perc","Mixed"},2));
 add(mpc::intParam("end_fill_seed","Fill Seed",1,1000000,1));add(mpc::boolParam("end_fill_lock","Fill Lock",false));
 add(mpc::boolParam("end_fill_roll","Roll End Fill",false));add(mpc::boolParam("end_fill_editor","Fill Editor",false));add(mpc::boolParam("end_fill_page","Open End Fill",false));text("end_fill_context","Fill Context");
 add(mpc::choiceParam("groove_rule_proxy","Groove Rule",{"Off","Sparse","Groove","Busy"},2));
 add(mpc::choiceParam("groove_bank","Groove Bank",{"Rhythm","Feel","Play","Break"},0));
 add(mpc::boolParam("groove_home","Open Groove",false));
 for(int i=0;i<16;++i)add(mpc::boolParam(("lane_dice_variation_"+std::to_string(i+1)).c_str(),("Lane Dice Variation "+std::to_string(i+1)).c_str(),false));
 add(mpc::boolParam("export_project","MPC Project",false));
 add(mpc::boolParam("project_form","Project Form",false));
 add(mpc::choiceParam("export_format","Export Format",{"XPM","Project","WAV","MIDI"},0));
 if(p.numParams()!=Count)throw std::runtime_error("Crate Dice parameter declaration mismatch");
}
} // namespace crate
